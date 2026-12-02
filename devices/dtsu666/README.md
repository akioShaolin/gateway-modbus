# CHINT DTSU666

## Do RTU ao espelho

O [estudo RTU](../../sketches/dtsu666-rtu-study/dtsu666-rtu-study.ino) montava o quadro de FC03 na UART de hardware, CRC-16 Modbus com byte baixo primeiro, e separava depuração na serial por software. Solicita pares de palavras para tensões, correntes, potências ativas e frequência. Aplica interpretação float e escala do sketch, aceitando os dois sentidos do CRC recebido; não documenta uma validação completa do identificador/função e do comprimento para toda resposta. A equivalência com o original foi verificada descontando fins de linha. Não é servidor de rede.

O [firmware autônomo](firmware/dtsu666_tcp/dtsu666_tcp.ino) usa mestre RTU com callbacks e servidor Modbus TCP na porta 502. Identifica o aparelho, verifica a relação de TC e passa por um ciclo de blocos; um ciclo concluído atualiza a sequência, o estado e a idade. Os valores são palavras espelhadas, não medidas convertidas pelo ESP.

| Faixa em hexadecimal | Contagem em palavras | Papel no código |
| --- | ---: | --- |
| `0x002B`, `0x0006` | 1 cada | Identificação e verificação de TC. |
| `0x150A`, `0x181E` | 26, 16 | Blocos A e B. |
| `0x150A`, `0x2044` | 26, 2 | Blocos C e D. C repete A e sobrescreve o espelho; não é outro endereço. |
| `0x3000–0x3002` | 3 | Estado, sequência e idade em segundos, gerados pelo gateway. |

A tabela é o recorte usado neste código-fonte. O autor confirmou que o [manual da CHINT para o DTSU666](https://www.chintglobal.com/content/dam/chint/global/product-center/instruments-meters/electricity-meter/din-rail-meter/dtsu666/manual/DTSU666%20DSSU666%20User%20Manual.pdf) foi a referência de mapa no projeto. Isso não torna os mapas das variantes iguais nem valida por si só cada conversão do código. O registrador de frequência do estudo RTU e o bloco da versão TCP não têm o mesmo início no código: não extrapole um contrato a partir do outro.

Os clientes Python foram recuperados junto do acervo do túnel, mas usam o espelho Modbus TCP deste gateway. [`tcpdata.py`](collectors/tcpdata.py) explora o espelho; [`tcpdata2.py`](collectors/tcpdata2.py) decodifica pares de palavras conforme suas hipóteses e grava o CSV no computador. Conversões e convenções de sinal ainda pedem comparação com uma leitura conhecida. O autor fez monitoramento remoto prolongado, mas o binário exato não foi identificado.
