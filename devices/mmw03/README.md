# WEG MMW03

O [firmware](firmware/mmw03/mmw03.ino) recuperado mantém um comentário de cabeçalho herdado do DTSU666. As chamadas e o mapa do código mostram outro experimento: mestre Modbus RTU local, servidor Modbus TCP/502, anúncio mDNS, verificação de modelo e TC e publicação de quatro blocos de palavras.

| Faixa | Contagem | O que se conhece |
| --- | ---: | --- |
| 650 decimal | 2 na leitura RTU | Modelo, inteiro de 32 bits e só leitura no [manual do MMW03-CH, cap. 4](https://static.weg.net/medias/downloadcenter/hba/h6c/WEG-multimedidor-MMW03-CH-manual-do-usuario-10006647116-pt.pdf). |
| 534 decimal | 2 na leitura RTU | O código trata como entrada de TC e usa a primeira palavra; interpretação/configuração física não verificada. |
| 0–15, 20–35, 40–55, 60–77 | 16, 16, 16, 18 | Blocos espelhados; são palavras, não 66 medidas convertidas. |
| `0x3000–0x3002` | 3 | Validade, sequência e idade geradas pelo ESP, separadas do mapa nativo. |

A comparação em `MODEL_EXPECTED` converte `0x873B00DB` para `uint16_t`, retendo `0x00DB`, e testa só `buf1[0]`. Isso pode aceitar por coincidência a palavra baixa se ela vier primeiro, mas não compara um identificador completo. O autor confirmou o manual MMW03-CH como referência do projeto. A identificação de 32 bits é um campo diferente das medições em float32; a verificação posterior da ordem nas medições não resolve esse defeito nem identifica o binário gravado. A cópia preserva o código histórico.

[data.py](collectors/data.py) é o coletor: descobre o serviço via mDNS, conecta ao ESP, consulta blocos e grava palavras decimais em um CSV com cabeçalho `timestamp;reg_…`. Em falhas, volta à descoberta/conexão. [status.py](collectors/status.py) é uma sonda separada: usa um endereço configurado para ler três palavras de diagnóstico e não produz o log de medições. Nenhum deles consulta o barramento RTU diretamente.

O autor confirma que houve uma única implementação de coletor CSV: primeiro gravava a cada 1 s, depois passou a 60 s para economizar espaço em disco. O fonte recuperado contém o segundo ajuste. Essa mudança no Python não determina a cadência RTU no ESP. Os dois registros, as lacunas e a [verificação posterior da decodificação](analysis/README.md) estão descritos sem divulgar as séries brutas.
