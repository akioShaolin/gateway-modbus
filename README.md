# Gateway Modbus

Depois do túnel, eu não queria que cada pedido e cada resposta tivessem de cruzar a rede dentro do prazo de uma conversa RS485. Coloquei a consulta no ESP8266 perto do equipamento. Ele podia ler em ciclos por Modbus RTU, espelhar o último resultado em registradores Modbus TCP e deixar o computador buscá-lo quando precisasse. O Python podia arquivar o que recebia; não era ele que iniciava cada transação no barramento do medidor.

| Equipamento | O que ficou no acervo |
| --- | --- |
| [CHINT DTSU666](devices/dtsu666/README.md) | Estudo RTU, [firmware de aquisição](devices/dtsu666/firmware/dtsu666_tcp/dtsu666_tcp.ino), [sonda do espelho](devices/dtsu666/collectors/tcpdata.py) e [coletor CSV](devices/dtsu666/collectors/tcpdata2.py). |
| [WEG MMW03](devices/mmw03/README.md) | [Firmware de espelho](devices/mmw03/firmware/mmw03/mmw03.ino), [coletor CSV](devices/mmw03/collectors/data.py), [sonda de diagnóstico](devices/mmw03/collectors/status.py) e [análise offline](devices/mmw03/analysis/README.md). |
| [PEXTRON URP6000](devices/urp6000/README.md) | Quatro gerações do firmware, [loggers históricos](devices/urp6000/python-loggers/) e [painel](devices/urp6000/web-dashboard/README.md). O Tank v6 foi usado na instalação; as medidas alimentaram o [Grid Export Lab](https://github.com/akioShaolin/grid-export-lab). |

São experimentos por equipamento, não um firmware unificado. A seleção de blocos está no firmware; a memória retém o quadro mais recente, não um histórico. O [protótipo Meter Smart Gateway](prototypes/meter-smart-gateway/README.md) foi uma tentativa de pensar a etapa seguinte: ler um medidor real e apresentar outro ao equipamento que esperava um mapa diferente. A tradução entre fabricantes não foi concluída.

## Estudos e fronteiras

- [dtsu666-rtu-study](sketches/dtsu666-rtu-study/dtsu666-rtu-study.ino) e [esp07-serial-passthrough](sketches/esp07-serial-passthrough/esp07-serial-passthrough.ino) são estudos preliminares, sem serviço de rede.
- [Túnel RTU sobre TCP](https://github.com/akioShaolin/tunel-rtu-tcp) transportava um quadro decidido pelo mestre externo. Não é Modbus TCP padrão. Uma [cópia histórica](https://github.com/akioShaolin/grid-export-lab/tree/c7c7674dc12fce81c1b2ef3026a0012d55c28e2d/01-rtu-tcp-tunnel) continua no Grid Export Lab.
- [Gateway de comandos](https://github.com/akioShaolin/grid-export-lab/tree/c7c7674dc12fce81c1b2ef3026a0012d55c28e2d/03-inverter-gateway): `station` executava escritas locais a pedido; `station2` acrescentou fila e pedidos de leitura de retorno. Nenhum dos dois fazia aquisição independente.

Comece pela [arquitetura](docs/arquitetura.md), pela [cronologia](docs/cronologia.md) e pela [proveniência](docs/proveniencia.md). Confira [limitações](docs/limitacoes.md) e [política de dados](docs/dados.md) antes de reutilizar o material. As fontes preservam defeitos históricos. Os modelos de configuração são exemplos; mantenha o laboratório isolado, sem expor serviços ou usá-los como proteção de instalação.

[Licença MIT](LICENSE) — Pedro Akio Sakuma, 2025-2026. Dependências externas não estão inclusas.
