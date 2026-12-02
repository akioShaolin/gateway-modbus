# Leitura offline do log MMW03

O CSV da fase de 1 s tem 226.286 linhas de dados e 70 colunas: carimbo de tempo, 66 palavras dos blocos e três de diagnóstico. Nas transições entre linhas, 204.639 intervalos são de 1 s; não há intervalos de exatamente 60 s. A maior lacuna é de 95.135 s. Estado 1 aparece em 151.589 linhas; estado 0, em 74.697. O contador repetiu em 74.552 transições e diminuiu em seis; essa diminuição não distingue reinício e retorno de contador sem outra evidência. A idade foi zero em 54.672 linhas e positiva nas demais. As contagens não identificam a compilação do firmware.

Há uma cópia parcial de 206.981 linhas, que é prefixo byte a byte do CSV da fase de 1 s; não some os dois. Já o registro posterior de 71.585 linhas acompanha a fase de aproximadamente 60 s. Ele não é prefixo do primeiro e os dois períodos não compartilham carimbos. A mudança de intervalo no mesmo coletor foi confirmada pelo autor; o CSV não mede a frequência física das consultas RTU.

Em uma revisão posterior, a ordem `ABCD` (palavra alta primeiro, com byte alto primeiro dentro de cada palavra) foi a única entre as quatro permutações testadas a produzir frequência, relações entre tensões e relações entre potência e fator de potência coerentes com os pares float32 do [mapa MMW03-CH](../README.md). Isso confirma uma forma de ler o recorte, não a calibração da instalação, a convenção de importação/exportação ou a configuração dos transformadores. Foi uma leitura dos arquivos depois do ensaio; o código histórico não foi reescrito para fazer essa conversão.

O script público abaixo continua limitado ao diagnóstico do CSV. Ele não exporta medições elétricas nem incorpora a análise privada.

Para reproduzir o derivado da Galeria sem levar os dados brutos ao site:

```sh
python analisar_log.py ARQUIVO_PRIVADO.csv --derivado mmw03-comunicacao.json
```

O programa valida as colunas de diagnóstico e percorre o CSV sem carregar a tabela inteira. Exporta só tempo decorrido (segundos a partir da primeira linha), quantidade de registros e porcentagem com bit 0 de estado ligado, arredondada a uma casa, por janela de uma hora. Sem interpolação: janelas vazias têm contagem zero e percentual nulo. Não exporta a data, palavras de medição, valores de sequência/idade individuais nem identificadores. O resumo impresso para inspeção local contém datas, então não o use como saída pública.
