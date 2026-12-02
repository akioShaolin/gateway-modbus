# Verificação dos acervos de aquisição

Este roteiro mantém os alvos históricos separados. A organização atual verificou os arquivos transferidos por hash e compilou o texto dos programas Python para conferir sintaxe; isso não comprova a compatibilidade do protocolo, nem testa uma instalação.

- Confira a [matriz do URP6000](../urp6000/README.md) antes de parear firmware e coletor. A v5 recuperada serve dados de teste; a v6 tem espelho e snapshot, mas não coincide com todos os offsets históricos.
- Use as configurações de exemplo como molde para arquivos locais ignorados. Valores de EEPROM persistidos não mudam com a troca dos defaults. Os exemplos não são credenciais de produção.
- Trabalhe em bancada isolada, sem controle ativo de geração e sem conexão a uma instalação. Compare palavras, indicadores de validade, sequência e idade com uma fonte conhecida antes de interpretar grandezas. Nunca confunda resposta TCP com uma atualização física.
- Use dados artificiais ou derivados revisados para testar CSV. A [política de dados](../../docs/dados.md) explica o que não sai do acervo privado.

Sem evidência de qual binário e ambiente histórico foram usados, o resultado de uma compilação atual deve ser registrado separadamente do uso em campo.
