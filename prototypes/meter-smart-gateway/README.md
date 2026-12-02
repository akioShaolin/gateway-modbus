# Meter Smart Gateway

Este é o nome público adotado para um protótipo histórico inacabado. A ideia era deixar um uBox ler o mapa do medidor real, mandar uma representação comum pela rede e fazer o outro uBox responder via RS485 como o medidor que o inversor ou o controlador esperava. Um exemplo pensado era **ler um MMW03 e apresentar um DTSU666**.

| Família preservada | Até onde o código vai |
| --- | --- |
| Rascunho modular | Separa Wi-Fi, Web, RTU e TCP; há opções de papel, áreas de registradores e rotinas de leitura/escrita. |
| Variantes `final` a `final_v4` | Configuração e papéis salvos em EEPROM, serviços Modbus e rotinas de transferência; não há mapas dos três medidores ligados a um tradutor. |
| Variante `final_v5` | Há chamada de leitura RTU e tentativa de transferência de registradores à outra ponta. O servidor expõe registradores, mas não constitui um emulador cruzado demonstrado. |

A lembrança da seleção de DTSU666, MMW03 e URP6000 descreve o conceito de interface. Não encontrei esses três perfis vinculados a rotinas de interpretação nos fontes recuperados. Ficaram faltando o contrato comum, tipos e escalas, sinal, validade, mapas de saída e teste de emulação com o receptor. Os desenhos disponíveis são evidências de projeto, não de fabricação.

As seis famílias de fontes foram copiadas para o acervo privado do Gateway com hashes. As cópias públicas ficam restritas a esta descrição: configurações, interface de administração, marcas, esquemas e direitos dos ativos precisam de revisão separada. O nome público não era o nome original do firmware e não altera sua EEPROM.
