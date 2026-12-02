# Onde cada operação acontece

| Arranjo | Quem decide a operação RTU? | O que cruza a rede? |
| --- | --- | --- |
| Túnel RTU sobre TCP | Mestre Modbus externo. | Quadros RTU com CRC, em envelope próprio. |
| Gateway de comandos | ESP executa a ação pedida pelo cliente. | Comando em texto e eventual retorno. |
| Gateway de aquisição | ESP consulta blocos em ciclos; o cliente não dispara cada operação no fio. | Modbus TCP padrão para consultar registradores já espelhados em memória. |
| Meter Smart Gateway | A ideia era separar leitor e provedor com papéis configuráveis. | Contrato comum imaginado para encaminhar dados normalizados; não foi concluído. |

Nos três medidores, o computador registra o que obtém do servidor. Escrever um CSV não significa que o computador virou mestre do barramento. Estado, sequência e idade ajudam a distinguir falta de atualização de um valor repetido; não demonstram sozinhos exatidão elétrica.

O Grid Export Lab **consome** a aquisição do URP6000 e fecha a malha em outra camada. Os firmwares de comando `station`/`station2` não fazem o polling do relé. O [quadro de compatibilidade](../devices/urp6000/README.md) não transforma os contratos históricos em um único protocolo.
