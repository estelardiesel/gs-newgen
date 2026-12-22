# GS-NEWGEN — especificação da interface TFT V1 (UI Rev A)

## Alvo ainda não congelado
- TFT nominal: 3,5 polegadas, sem touch.
- O repositório tem configuração demonstrativa ILI9488, 480x320 em landscape. Isso não prova que o módulo adquirido use esse controlador ou resolução.
- Antes de liberar GPIO e PCB, confirmar MPN do display, controlador, resolução nativa, interface, tensão lógica, corrente do backlight e pinout do conector.

## Painel de comandos
Quatro botões físicos, funções:
1. BACK — retorna à tela anterior/cancela navegação; durante aquisição não interrompe silenciosamente uma leitura em andamento.
2. NEXT — move seleção ou página.
3. CONFIRM — confirma opção selecionada.
4. START_TEST — inicia diagnóstico somente após autotestes e validação de conexão/alimentação.
START_TEST deve ser fisicamente destacado, exigir debounce e borda de pressionamento; considerar confirmação em tela para evitar acionamento acidental.

## Telas
- BOOT/SELF_TEST: versão firmware, alimentação, autoteste de comunicação dos ADCs e display.
- HOME: estado do equipamento, conexão da GS, botão/ação iniciar.
- SCANNING: progresso, tempo decorrido, grupo/canal em leitura e cancelamento seguro.
- RESULTS: 50 pontos com rótulo, tensão em 0,1 V, estado e paginação.
- CHANNEL_DETAIL: tensão sem arredondamento internamente, faixa esperada, limite configurado, calibração e timestamp.
- FAULT: código de falha, dispositivo ADC, ação recomendada.
- SERVICE: versão, calibração, autoteste e diagnóstico SPI.

## Regras de segurança e integridade
- Firmware não deve exibir leituras fictícias como se fossem reais.
- Até front-end, pinagem e calibração serem validados, a interface deve exibir "SIMULAÇÃO" ou "NÃO CALIBRADO".
- Nunca pintar canal de verde apenas porque a comunicação ADC funcionou; aprovação depende de limites elétricos validados por perfil GS.
- Valores inválidos, antigos, ausentes, saturados ou sem calibração não podem ser tratados como OK.
- Guardar leitura bruta e tensão calculada com timestamp monotônico.
- Arredondar apenas a apresentação para 0,1 V.
- Renderização da TFT não pode bloquear o scheduler de aquisição.

## Layout sugerido 480x320 landscape (apenas protótipo)
- Barra superior: GS-NEWGEN, perfil GS, alimentação e estado.
- Área central: tabela de quatro a seis canais por página.
- Rodapé: progresso/tempo e funções de botões.
A geometria será adaptada após o módulo TFT real ser escolhido.

## Critérios de aceitação
- Operar sem rede e sem touch.
- Quatro botões reconhecidos com debounce e sem repetição fantasma.
- START_TEST bloqueado quando autoteste, mapa ou calibração falharem.
- Uma varredura completa não pode ser bloqueada por refresh da TFT.
- Falha de ADC invalida o grupo de oito canais daquele dispositivo.
