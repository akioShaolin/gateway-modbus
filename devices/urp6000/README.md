# PEXTRON URP6000

O uBox reaproveitado consulta o relé no RS485 e expõe dados para outros componentes. O [Grid Export Lab](https://github.com/akioShaolin/grid-export-lab) é a malha que usa essas medidas, não o repositório canônico da aquisição.

| Geração | Contrato histórico e acompanhamento |
| --- | --- |
| [v3](gateway-v3/README.md) | Espelho e diagnóstico em `0x3000–0x3002`. [Logger do v3](python-loggers/mirror-v3/README.md). |
| [v4](gateway-v4/README.md) | Espelho, diagnóstico em `0x0100`, frequência e fator de deslocamento/cosseno. [Básico](python-loggers/mirror-v4-basic/README.md) e [frequência](python-loggers/mirror-v4-frequency/README.md). |
| [v5 experimental](gateway-v5-experimental/README.md) | Snapshot de 32 palavras em `0x0200`; o fonte recuperado tem `ENABLE_RTU=0` e gera dados de teste. [Coletor do contrato experimental](python-loggers/snapshot-v5/README.md). |
| [v6](gateway-v6/README.md) | Espelho **e** snapshot `0x0200` de 32 palavras, diagnóstico ampliado, EEPROM, OTA web e mDNS. [Painel histórico](web-dashboard/README.md); [outro leitor do espelho](python-loggers/plot-mirror/README.md) não é prova de pareamento. |

O autor confirmou que a aquisição na instalação usava o **Tank v6**. A revisão do coletor Python usada em campo não é conhecida. O cabeçalho coincide com o do script v5 recuperado, mas isso não comprova que ele foi usado.

No snapshot, o v6 escreve a potência a partir do índice 19; o coletor v5 arquivado começa no índice 18. O v6 publica o último erro RTU no índice 31, não no 26. Na faixa de diagnóstico, o v6 coloca a idade na posição que o script v5 interpreta como RSSI. Compartilhar o endereço inicial e o tamanho do snapshot não torna os contratos compatíveis. Não reaplique as conversões desse Python sobre os CSVs históricos como se o pareamento estivesse confirmado.

O acervo veio da [árvore histórica do Grid Export Lab](https://github.com/akioShaolin/grid-export-lab/tree/1806a7f7340423ae79e41c6a430d4f814a99704f/01-urp6000-monitor); os README de cada pasta registram suas fontes. Não há manual nem mapa completo redistribuído aqui. [Manual: área de downloads PEXTRON](https://www.pextron.com/area-de-download/).

A [licença deste acervo transferido](LICENSE) conserva o aviso MIT do Grid Export Lab, com o copyright original.
