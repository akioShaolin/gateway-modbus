/*
  ESP8266 - DTSU666 RTU -> espelho em Holding Registers -> Modbus TCP server

  Bibliotecas (Alexander Emelianov):
    - ModbusRTU.h
    - ModbusIP_ESP8266.h

  Estratégia:
    - RTU Master lê o medidor (slave 1) e grava em espelho
    - TCP Server expõe Holding Registers com os MESMOS endereços
*/

#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <Ticker.h>
#include <ModbusRTU.h>
#include <ModbusIP_ESP8266.h>

enum CyStep : uint8_t; //Manter essa linha, pois pode dar erro nos CySteps

// Definição dos pinos
#define LED_PIN           LED_BUILTIN   //  GPIO2 - Led Built in

#define BTN_PIN           0             // Botão da placa com pull up
#define HALF_OR_FULL_PIN  13            // Half-Duplex:LOW  Full-Duplex-HIGH

// -------------------- WiFi --------------------
static const char* WIFI_SSID = "REDE-DE-BANCADA";
static const char* WIFI_PASS = "TROQUE-ESTA-SENHA";

// ========================= TCP / mDNS =========================
static const uint16_t TCP_PORT = 502;
static const char* MDNS_HOST = "mmw03";         // mmw03.local

// ========================= CONTROL =========================
static const uint32_t CONTROL_PERIOD_MS = 300;       // 300ms
static const uint32_t WIFI_RETRY_MS = 10000;

// -------------------- Modbus --------------------
const int BAUD                        = 38400;
static const uint8_t  SLAVE_ID        = 0x01;

// Registradores / valores
static const uint16_t REG_MODEL       = 650;
static const uint16_t MODEL_EXPECTED  = 0x873B00DB;

static const uint16_t REG_CT          = 534;

static const uint16_t REG_A_START     = 0;
static const uint16_t REG_A_LEN       = 16;

static const uint16_t REG_B_START     = 20;
static const uint16_t REG_B_LEN       = 16;

static const uint16_t REG_C_START     = 40;
static const uint16_t REG_C_LEN       = 16;

static const uint16_t REG_D_START     = 60;
static const uint16_t REG_D_LEN       = 18;

// Timings
static const uint32_t WAIT_MODEL_PERIOD_MS   = 2000;
static const uint32_t CYCLIC_PERIOD_MS       = 300;
static const uint8_t  CYCLIC_MAX_RETRIES     = 2;

// RS485 DE/RE (ajuste conforme seu hardware)
static const uint8_t PIN_RS485_DE_RE = 12;

static const uint32_t RTU_TXN_TIMEOUT_MS = 500; // ajuste: 300~800ms
uint32_t rtuTxnStart = 0;

static const uint16_t REG_STATUS = 0x3000;
static const uint16_t REG_SEQ    = 0x3001;
static const uint16_t REG_AGE_S  = 0x3002;   // idade em segundos (simples)

uint8_t fullCyclesDone = 0;
static const uint8_t CYCLES_BEFORE_RECHECK = 5;

// -------------------- Objetos --------------------
Ticker tick1s;
ModbusRTU mbRTU;
ModbusIP  mbTCP;

volatile bool tickFlag = false;

bool mdnsActive = false;
uint32_t lastWiFiAttemptMs = 0;

void onTick() {
  tickFlag = true;
}

// -------------------- Espelho de Holding Regs --------------------
// Em vez de um array gigante, vamos armazenar via mbTCP.Hreg(addr, val).
// (O ModbusIP do Emelianov mantém os Hregs internamente.)

// -------------------- Máquina de estados --------------------
enum SystemState : uint8_t {
  S_WAIT_MODEL = 0,
  S_VALIDATE_CT,
  S_CYCLIC
};

SystemState state = S_WAIT_MODEL;

enum LedState {
  LED_OFF = 0,
  LED_WIFI_OK,
  LED_RTU_ERROR,
  LED_ALL_OK
};

LedState ledState = LED_OFF;

// Controle geral de request RTU assíncrona
struct RtuReq {
  bool busy = false;
  uint16_t addr = 0;
  uint16_t len  = 0;
  uint16_t* buf = nullptr;
  bool ok = false;      // resultado da última transação
} rtu;

// Buffers temporários
uint16_t buf1[32];

// Controle S_WAIT_MODEL
uint32_t tNextWaitModel = 0;
uint16_t modelStored = 0;

// Controle S_CYCLIC
enum CyStep : uint8_t {
  CY_A = 0,
  CY_B,
  CY_C,
  CY_D
};

CyStep cyStep = CY_A;
uint8_t cyRetries = 0;
uint32_t tNextCycleStart = 0;

// -------------------- Helpers: RS485 direction --------------------
static inline void rs485TxEnable(bool en) {
  digitalWrite(PIN_RS485_DE_RE, en ? HIGH : LOW);
}

// -------------------- Helpers: registrar ranges no TCP --------------------
// O ModbusIP permite reservar ranges: addHreg(start, initVal, count)
void tcpReserveRegs() {
  // MODEL e CT
  mbTCP.addHreg(REG_MODEL, 0);
  mbTCP.addHreg(REG_CT, 0);

  // Blocos cíclicos
  mbTCP.addHreg(REG_A_START, 0, REG_A_LEN);
  mbTCP.addHreg(REG_B_START, 0, REG_B_LEN);
  mbTCP.addHreg(REG_C_START, 0, REG_C_LEN);
  mbTCP.addHreg(REG_D_START, 0, REG_D_LEN);

  mbTCP.addHreg(REG_STATUS, 0);
  mbTCP.addHreg(REG_SEQ, 0);
  mbTCP.addHreg(REG_AGE_S, 0);
}

// Escreve no espelho TCP
static inline void mirrorWrite(uint16_t reg, uint16_t val) {
  mbTCP.Hreg(reg, val);
}

// Escreve bloco no espelho TCP
static inline void mirrorWriteBlock(uint16_t start, const uint16_t* data, uint16_t len) {
  for (uint16_t i = 0; i < len; i++) {
    mbTCP.Hreg(start + i, data[i]);
  }
}

// -------------------- RTU request assíncrona --------------------
bool rtuReadHreg(uint16_t addr, uint16_t* dst, uint16_t len) {
  if (rtu.busy) return false;

  rtu.busy = true;
  rtu.addr = addr;
  rtu.len  = len;
  rtu.buf  = dst;
  rtu.ok   = false;

  rtuTxnStart = millis();

  // callback: resultado da transação
  auto cb = [](Modbus::ResultCode event, uint16_t, void* data) -> bool {
    (void)data;
    // Nota: aqui acessamos o "rtu" global (simples e direto pro esqueleto)
    rtu.ok = (event == Modbus::EX_SUCCESS);
    rtu.busy = false;
    return true;
  };

  // direção TX é gerenciada pelo callback de preTransmission/postTransmission (abaixo)
  // Aqui só dispara a leitura
  bool started = mbRTU.readHreg(SLAVE_ID, addr, dst, len, cb);

  if (!started) {
    rtu.busy = false;
    rtu.ok = false;
    return false;
  }
  return true;
}

// -------------------- Mudança de estado (reset de variáveis) --------------------
void gotoWaitModel() {
  state = S_WAIT_MODEL;
  tNextWaitModel = 0;
  // reset dos controles
  cyStep = CY_A;
  cyRetries = 0;
  fullCyclesDone = 0;
  tNextCycleStart = 0;
}

// -------------------- Estado 1: WAIT_MODEL --------------------
void handleWaitModel(uint32_t now) {
  if (now < tNextWaitModel) return;
  tNextWaitModel = now + WAIT_MODEL_PERIOD_MS;

  // dispara leitura se não houver req pendente
  if (!rtu.busy) {
    rtuReadHreg(REG_MODEL, buf1, 2); 
  }
}

// -------------------- Estado 2: VALIDATE_CT --------------------
void handleValidateCt(uint32_t now) {
  (void)now;
  if (!rtu.busy) {
    rtuReadHreg(REG_CT, buf1, 2);
  }
}

// -------------------- Estado 3: CYCLIC --------------------
bool cyclicStartStep(CyStep step) {
  switch(step) {
    case CY_A:      return rtuReadHreg(REG_A_START, buf1, REG_A_LEN);
    case CY_B:      return rtuReadHreg(REG_B_START, buf1, REG_B_LEN);
    case CY_C:      return rtuReadHreg(REG_C_START, buf1, REG_C_LEN);
    case CY_D:      return rtuReadHreg(REG_D_START, buf1, REG_D_LEN);
  }
  return false;
}

void cyclicCommitStep(CyStep step) {
  switch(step) {
    case CY_A:       mirrorWriteBlock(REG_A_START, buf1, REG_A_LEN); break;
    case CY_B:       mirrorWriteBlock(REG_B_START, buf1, REG_B_LEN); break;
    case CY_C:       mirrorWriteBlock(REG_C_START, buf1, REG_C_LEN); break;
    case CY_D:       mirrorWriteBlock(REG_D_START, buf1, REG_D_LEN); break;
  }
}

void handleCyclic(uint32_t now) {
  if (rtu.busy) return;
  if (now < tNextCycleStart) return;
  
  if (!cyclicStartStep(cyStep)) {
    cyRetries++;
    if (cyRetries > CYCLIC_MAX_RETRIES) {
      mbTCP.Hreg(REG_STATUS, 0);
      gotoWaitModel();
    } else {
      tNextCycleStart = now + 100;
    }
  }
}

void handleLed() {
  static uint32_t tLed = 0;
  static bool ledOn = false;
  uint32_t now = millis();

  switch (ledState) {

    case LED_OFF:
      digitalWrite(LED_PIN, HIGH);  // LED off (ativo em LOW)
      break;

    case LED_WIFI_OK:  // 2 Hz
      if (now - tLed >= 250) {
        tLed = now;
        ledOn = !ledOn;
        digitalWrite(LED_PIN, ledOn ? LOW : HIGH);
      }
      break;

    case LED_RTU_ERROR:  // 1 Hz
      if (now - tLed >= 500) {
        tLed = now;
        ledOn = !ledOn;
        digitalWrite(LED_PIN, ledOn ? LOW : HIGH);
      }
      break;

    case LED_ALL_OK:
      digitalWrite(LED_PIN, LOW);  // ligado fixo
      break;
  }
}

void ensureWiFiConnected() {
  if (WiFi.status() == WL_CONNECTED) return;
  
  uint32_t now = millis();
  if (now - lastWiFiAttemptMs < WIFI_RETRY_MS) return;
  lastWiFiAttemptMs = now;

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
}

void startMdns(){
  if (mdnsActive || WiFi.status() != WL_CONNECTED) return;

  if (MDNS.begin(MDNS_HOST)) {
    MDNS.addService("modbus", "tcp", TCP_PORT);
    MDNS.addServiceTxt("modbus", "tcp", "dev", "mmw03");
    MDNS.addServiceTxt("modbus", "tcp", "ip", WiFi.localIP().toString());
    mdnsActive = true;      
  }
}

void stopMdns() {
  if (!mdnsActive) return;
  MDNS.end();
  mdnsActive = false;
}

// -------------------- Setup/Loop: integração com callbacks e transições --------------------
void setup() {

  Serial.begin(BAUD, SERIAL_8N1); // ajuste se necessário
  delay(200);

  // O pino HALF_OR_FULL_PIN se refere a Half ou Full Duplex, devido a um HC4066 selecionando entre 2 transceivers de RS485.
  pinMode(HALF_OR_FULL_PIN, OUTPUT);
  pinMode(PIN_RS485_DE_RE, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP); 

  digitalWrite(HALF_OR_FULL_PIN, LOW);  //Define a Rede RS485 como Half Duplex
  digitalWrite(LED_PIN, HIGH); // Inicia o led como desligado

  // WiFi
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.setSleepMode(WIFI_NONE_SLEEP);   // <<< aumenta estabilidade
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) {
    delay(200);
  }

  // TCP Modbus
  mbTCP.server(TCP_PORT);
  tcpReserveRegs();

  // RTU Master
  mbRTU.begin(&Serial, PIN_RS485_DE_RE);
  mbRTU.master();
  rs485TxEnable(false);

  mbTCP.Hreg(REG_STATUS, 0x0000);  // inválido
  gotoWaitModel();

  tick1s.attach_ms(CONTROL_PERIOD_MS, onTick);
}

void loop() {
  uint32_t now = millis();

  // Rotina que mantém o Wifi e TCT conectados
  static bool announcedIp = false;
  static bool announcedDown = false;
  static bool lastBusy = false;

  ensureWiFiConnected();
  if (WiFi.status() == WL_CONNECTED) {
    if (!announcedIp) {
      announcedIp = true;
      announcedDown = false;
      stopMdns();
      startMdns();
    }
    if (mdnsActive) MDNS.update();
  } else {
    if (!announcedDown) {
      announcedDown = true;
      announcedIp = false;
      stopMdns();
    }
    ledState = LED_OFF;
  }

  // tarefas contínuas
  mbTCP.task();
  mbRTU.task();
  yield();

  if (tickFlag) {
    tickFlag = false;
    uint16_t age = mbTCP.Hreg(REG_AGE_S);
    if (age < 65535) mbTCP.Hreg(REG_AGE_S, age + 1);
  }

// RTU e a maquina de estados
  if (rtu.busy && (millis() - rtuTxnStart) > RTU_TXN_TIMEOUT_MS) {
    // força saída de busy para não travar o sistema
    rtu.busy = false;
    rtu.ok = false;
    // sinaliza falha e reinicia estados
    //ledState = LED_RTU_ERROR;
    mbTCP.Hreg(REG_STATUS, 0x0000);  // inválido
    gotoWaitModel();
  }

// -------------------- Pós-callback: checagens e transições --------------------
  // A biblioteca chama callback e libera rtu.busy.
  // Então aqui fazemos as decisões quando uma transação termina.
  if (lastBusy && !rtu.busy) {
    if (state == S_WAIT_MODEL) {
      if (rtu.ok && buf1[0] == MODEL_EXPECTED) {
        modelStored = buf1[0];
        mirrorWrite(REG_MODEL, modelStored);
        // vai para validação do CT
        state = S_VALIDATE_CT;
      } else {
        mbTCP.Hreg(REG_STATUS, 0);
        tNextWaitModel = now + WAIT_MODEL_PERIOD_MS;
      }
    }
    else if (state == S_VALIDATE_CT) {
      if (rtu.ok) {
        mirrorWrite(REG_CT, buf1[0]);
        state = S_CYCLIC;
        cyStep = CY_A;
        cyRetries = 0;
        fullCyclesDone = 0;
        tNextCycleStart = now;
      } else {
        mbTCP.Hreg(REG_STATUS, 0);
        gotoWaitModel();
      }
    }
    else if (state == S_CYCLIC) {
      if (!rtu.ok) {
        cyRetries++;
        if (cyRetries > CYCLIC_MAX_RETRIES) {
          //ledState = LED_RTU_ERROR;
          mbTCP.Hreg(REG_STATUS, 0x0000);  // inválido
          gotoWaitModel();
        } else {
          tNextCycleStart = now + 100;
        }
      } else {
        // sucesso: commit e avança step
        cyclicCommitStep(cyStep);
        cyRetries = 0;

        if (cyStep == CY_D) {
          mbTCP.Hreg(REG_STATUS, 0x0001);
          mbTCP.Hreg(REG_SEQ, (mbTCP.Hreg(REG_SEQ) + 1) & 0xFFFF);
          mbTCP.Hreg(REG_AGE_S, 0);

          fullCyclesDone++;

          if (fullCyclesDone >= CYCLES_BEFORE_RECHECK) {
            gotoWaitModel();
          } else {
            cyStep = CY_A;
            tNextCycleStart = now + CYCLIC_PERIOD_MS;
          }
        }else {
          cyStep = (CyStep)((uint8_t)cyStep + 1);
          tNextCycleStart = now + 10;
        }
      }
    }
  }

  lastBusy = rtu.busy;

  if (WiFi.status() == WL_CONNECTED && state != S_CYCLIC) {
    ledState = LED_WIFI_OK;
  }

  // -------------------- Executa estado atual --------------------
  switch(state) {
    case S_WAIT_MODEL:
      handleWaitModel(now);
      break;

    case S_VALIDATE_CT:
      handleValidateCt(now);
      break;

    case S_CYCLIC:
      ledState = LED_ALL_OK;
      handleCyclic(now);
      break;
  }

  handleLed();
}