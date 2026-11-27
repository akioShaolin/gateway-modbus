# Gateway Modbus

Eu queria saber se dois dataloggers SolarView uBox reaproveitados podiam levar uma conversa Modbus de um trecho RS485 a outro sem que eu precisasse passar um cabo comprido. O teste entre um WEG SIW500H e um ED100 fez algumas leituras chegarem ao portal, mas perdeu muitas respostas. A ideia original não ficou confiável. A experiência acabou servindo para outra coisa: fazer a leitura ou executar a operação junto do equipamento e usar a rede para pedir o trabalho e acompanhar o resultado.

![Montagem do ensaio do túnel TCP, com o ED100 e um módulo ligado na bancada](media/capa.webp)

## O que está aqui

| Sketch | O que eu estava testando |
| --- | --- |
| [dtsu666-rtu-study](sketches/dtsu666-rtu-study/dtsu666-rtu-study.ino) | Leitura Modbus RTU de um CHINT DTSU666: montar o quadro, calcular o CRC e manter a depuração em outra porta serial. |
| [esp07-serial-passthrough](sketches/esp07-serial-passthrough/esp07-serial-passthrough.ino) | Rascunho atribuído no cabeçalho ao Manus AI. Repassa bytes entre a UART do hardware e uma serial por software, sem rede. |

As duas pastas usam a convenção da Arduino IDE: a pasta tem o mesmo nome que o arquivo `.ino`. Os sketches usam o core Arduino para ESP8266, com `SoftwareSerial` e `Ticker`. O SolarView tem um transceptor RS485 externo à UART; os comentários são históricos e não substituem a conferência do circuito. As limitações e os nomes de origem estão na [proveniência](docs/proveniencia.md).

## Onde o trabalho continuou

- [Túnel RTU sobre TCP — Grid Export Lab](https://github.com/akioShaolin/grid-export-lab/tree/main/01-rtu-tcp-tunnel): um uBox recebia o pedido serial do logger e outro entregava o mesmo quadro ao inversor. O TCP carregava um envelope próprio; não era Modbus TCP padrão.
- [Gateway de comandos — Grid Export Lab](https://github.com/akioShaolin/grid-export-lab/tree/main/03-inverter-gateway): em vez de esperar um quadro pronto, o ESP8266 interpretava comandos em texto e iniciava operações Modbus RTU. A segunda versão colocou os pedidos em fila e incorporou leituras de retorno.

O acompanhamento remoto de medidores foi outro desdobramento. Os estudos `21.dtsu666TCP` e `26.mmw03TCP` ficam reservados para artigos próprios e não acompanham este acervo. Veja a [arquitetura](docs/arquitetura.md) para entender o que mudou de um arranjo para outro.

Estes sketches são registros de experimentos, não firmware de produção. O ensaio não demonstrou que uma rede sem fio pudesse assumir sozinha o controle de injeção de energia. Para isso, o comportamento na perda de comunicação e as proteções independentes precisam fazer parte do sistema.

## Licença

[MIT](LICENSE) — Pedro Akio Sakuma, 2025-2026.
