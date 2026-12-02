from pymodbus.client import ModbusTcpClient
import time

IP = "192.0.2.20"
PORT = 502
UNIT = 1

REG_STATUS = 0x3000
REG_SEQ = 0x3001
REG_AGE = 0x3002

client = ModbusTcpClient(IP, port=PORT)

if not client.connect():
    print("Não conseguiu conectar")
    exit()

print("Conectado")

try:
    while True:
        rr = client.read_holding_registers(REG_STATUS, 3, slave=UNIT)

        if rr.isError():
            print("Erro na leitura")
        else:
            status = rr.registers[0]
            seq = rr.registers[1]
            age = rr.registers[2]

            print(f"STATUS={status}  SEQ={seq}  AGE={age}")

        time.sleep(1)

except KeyboardInterrupt:
    print("Encerrando")

client.close()