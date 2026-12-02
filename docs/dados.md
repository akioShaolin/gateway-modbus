# Política de dados

Registros operacionais e cadernos de análise ficam fora do Git. A Galeria não serve o CSV integral nem as palavras de 16 bits do MMW03. O único derivado desta coleta é diagnóstico: contagem de linhas e proporção de bit de validade, em janelas horárias de tempo decorrido.

Não há data absoluta, endereço de rede, identificação de instalação, valor elétrico ou amostra de registrador nesse derivado. Em janelas sem linhas, a contagem é zero e a proporção fica ausente. Um estado marcado válido não é garantia de dado novo ou de medida correta. A [análise MMW03](../devices/mmw03/analysis/README.md) descreve a extração e a discrepância de cadência.

A [análise posterior do MMW03](../devices/mmw03/analysis/README.md) documenta a ordem encontrada nos pares de palavras, sem publicar as séries elétricas. Para o URP6000, as diferenças entre o coletor recuperado e o Tank v6 impedem corrigir o CSV histórico só a partir do nome das colunas. Não redistribua manuais ou mapas proprietários.
