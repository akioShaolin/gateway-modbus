# Proveniência

| Origem histórica | Cópia ou referência |
| --- | --- |
| `7.dtsu666/7.dtsu666.ino` | Estudo em `sketches/dtsu666-rtu-study/`. Idêntico após normalização de fim de linha. |
| `11.esp07_modbus_gateway/` | `sketches/esp07-serial-passthrough/`. Preserva o crédito a Manus AI; a UART efetivamente usada para transmitir não coincide com todos os comentários. |
| `21.dtsu666TCP/21.dtsu666TCP.ino` | `devices/dtsu666/firmware/dtsu666_tcp/dtsu666_tcp.ino`: renomeado para convenção Arduino e sanitizado. |
| `py4.ModbusTCP/` do acervo irmão do túnel | `devices/dtsu666/collectors/`: endereços de exemplo; sem os CSVs originais. |
| `26.mmw03TCP/` | [`devices/mmw03/`](../devices/mmw03/README.md): `mmw03.ino`, `data.py` e `status.py`. As três fontes da segunda cópia privada são idênticas byte a byte às da primeira; não há outra variante de firmware ou coletor nessa cópia. Nenhum CSV foi importado. |
| `01-urp6000-monitor/` do Grid Export Lab | `devices/urp6000/`: 33 arquivos transferidos inicialmente com verificação de SHA-256. Na revisão de publicação, o endereço usado pela sonda de rota do painel foi substituído por um exemplo de documentação. [Árvore pública histórica](https://github.com/akioShaolin/grid-export-lab/tree/1806a7f7340423ae79e41c6a430d4f814a99704f/01-urp6000-monitor). |
| Protótipo de papéis e espelhamento | [Meter Smart Gateway](../prototypes/meter-smart-gateway/README.md): nome neutro adotado no arquivo público. Os nomes originais e hashes constam do inventário local privado. |
| Firmwares de comando do inversor | [Referência fixa no Grid Export Lab](https://github.com/akioShaolin/grid-export-lab/tree/c7c7674dc12fce81c1b2ef3026a0012d55c28e2d/03-inverter-gateway), sem duplicação. |

Os originais não foram alterados. A sanitização troca credenciais e rede por exemplos sem reescrever algoritmos, tipos ou parâmetros de comunicação do barramento. O Tank v6 foi confirmado como firmware de aquisição na instalação; isso não identifica a compilação do binário ou a revisão do coletor Python usada em campo.
