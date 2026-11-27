# Da porta serial ao gateway

## A ideia inicial e o ensaio real

A primeira ideia era ligar um medidor e um controlador separados por um trecho longo numa instalação fotovoltaica. O ensaio de que há registro foi diferente: dois SolarView reaproveitados ficaram entre um datalogger ED100 e um inversor WEG SIW500H. O logger continuava iniciando as consultas e o inversor continuava respondendo.

```text
ED100 ← RS485 → uBox cliente ← TCP com envelope próprio → uBox servidor ← RS485 → SIW500H
```

No código do túnel, o cliente TCP recebe um quadro RTU do logger. O servidor TCP tira o quadro do envelope e o transmite pela outra porta RS485. A resposta percorre o caminho inverso. Os papéis TCP dos dois uBox não mudam os papéis Modbus dos equipamentos conectados a eles.

## Quem faz a operação?

| Arranjo | O que o dispositivo intermediário faz |
| --- | --- |
| Passagem serial | Repassa bytes de uma porta para outra, sem interpretar a operação Modbus. |
| Túnel | Transporta o quadro RTU inteiro, com CRC, num envelope próprio com assinatura, número de sequência e tamanho. Não consulta por conta própria. |
| Gateway de comandos | Interpreta um pedido em texto, inicia a operação RTU e pode apresentar o resultado. A escrita do pedido e a leitura de volta são operações distintas. |

O Modbus TCP padrão usa um cabeçalho MBAP. Nem o envelope do túnel nem os comandos em texto são mensagens Modbus TCP. Consultar periodicamente um medidor e servir a última leitura é outra arquitetura: o valor exibido pode ser antigo, então convém distinguir valor, estado da comunicação e idade do dado.

## O que o ensaio mostrou

Algumas leituras do logger apareceram no portal, mas a maioria das respostas se perdeu. Um sniffer RS485 foi usado em paralelo para observar o tráfego. Indicadores acesos nas caixas ou a presença de cabos ajudam a entender a montagem; não demonstram a entrega dos quadros ou a estabilidade da conexão. Tempos de espera, tentativas e reconexões foram parte do aprendizado, não uma comprovação de segurança.
