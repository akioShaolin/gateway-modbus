# Limitações conhecidas

- **DTSU666 preliminar:** a recepção aceita o CRC nas duas ordens e não deve ser tratada como validação completa do pedido/resposta. Endereços e escala descritos no estudo são do contexto histórico, não um mapa universal.
- **DTSU666 autônomo:** os blocos A e C leem a mesma faixa e escrevem os mesmos endereços. O código evita alocá-los duas vezes, mas faz duas transações. O segundo resultado pode sobrescrever o primeiro. Não há evidência do motivo.
- **MMW03:** a identificação pede duas palavras, mas compara uma. A constante de 32 bits é truncada no tipo de 16 bits. A ordem verificada nas medições float32 não determina a ordem do identificador inteiro, nem a revisão do firmware em campo.
- **Python:** os coletores MMW03 preservam chamadas históricas de `pymodbus`, com `slave=` e contagem posicional. Versões da API variam; a verificação de sintaxe não valida conexão ou compatibilidade com uma release moderna.
- **URP6000:** v3 e v4 publicam espelhos diferentes. v5 e v6 possuem snapshot no mesmo início, mas os offsets esperados pelo host e os diagnósticos não são equivalentes. A v5 recuperada deixa RTU desligado.
- **Meter Smart Gateway:** há rascunhos de papel, estado e rede, não tradução universal. Nenhuma prova de emulação cruzada, modelo normalizado, operação em produção ou proteção na perda de comunicação.
- A compilação, quando realizada, não é prova de pareamento físico, frescor ou escala. Não trate endereços e exemplos como instruções para operar instalações.
