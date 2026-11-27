# Proveniência dos arquivos

| Arquivo histórico | Caminho público |
| --- | --- |
| `7.dtsu666/7.dtsu666.ino` | `sketches/dtsu666-rtu-study/dtsu666-rtu-study.ino` |
| `11.esp07_modbus_gateway/11.esp07_modbus_gateway.ino` | `sketches/esp07-serial-passthrough/esp07-serial-passthrough.ino` |
| Foto da montagem | `media/capa.webp` |
| Conversa sobre o comportamento do túnel TCP | `media/reflexao-sobre-o-tunel.webp` |

Os dois sketches mantêm o comportamento histórico, incluindo o crédito a Manus AI no segundo. Os nomes mudaram para facilitar a leitura e a abertura pela Arduino IDE. Os originais ficam fora do repositório público.

O estudo do DTSU666 tem um conjunto fixo de leituras da variante ensaiada; não é um mapa universal para aparelhos vendidos com esse nome. O outro rascunho tem uma divergência de documentação: o objeto chamado `RS485Serial` é a serial por software, mas o ramo que habilita a transmissão pelo transceptor escreve na UART de hardware (`Serial`). O `Serial.flush()` espera por essa mesma UART, não pela `SoftwareSerial`. A volta escreve em `RS485Serial`. Os comentários de pinagem e as definições também divergem. É material de estudo, não uma instrução de cabeamento ou uma validação em bancada.

As duas imagens são cópias WebP sem metadados pessoais. Configuração de rede, vídeo histórico, capturas de campo brutas, logs, fontes já canônicas e experimentos reservados não fazem parte desta pasta.
