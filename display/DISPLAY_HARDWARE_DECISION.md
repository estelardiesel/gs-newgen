# Display — decisão de hardware GS-NEWGEN

## Requisitos definidos
- Diagonal: 3,5 polegadas.
- Sem touch.
- Interface horizontal (landscape).
- Controlador inicial: ESP32-WROOM-32.
- Uso: diagnóstico automático dos 50 pontos, visualização de tensão e estado.

## Módulo candidato
TFT 3,5", 480 x 320, controlador ILI9488, interface SPI, lógica de 3,3 V compatível, sem touch.

Este é um perfil de compra candidato, não uma peça já homologada. Existem placas ILI9488 SPI e versões paralelas com pinagens diferentes. Antes de comprar, exigir do vendedor:
1. Controlador ILI9488 explicitamente identificado.
2. Interface SPI de 4 fios (SCLK, MOSI, MISO quando necessário, CS, DC e RESET).
3. Resolução 480 x 320.
4. Alimentação e níveis lógicos compatíveis com 3,3 V do ESP32; se a placa exigir 5 V, verificar regulador e conversores de nível integrados.
5. Pinout e esquema do módulo.
6. Confirmar se o backlight tem resistor/driver integrado e sua corrente.
7. Sem necessidade de touch controller.

## Configuração de software atual
O firmware usa TFT_eSPI e possui configuração preliminar ILI9488. Não considerar os pinos atuais definitivos até receber o modelo exato do módulo e validar o barramento SPI compartilhado com os ADCs.

## Operação sem touch
Proposta de quatro botões físicos:
- INICIAR / REPETIR diagnóstico.
- PARAR / VOLTAR.
- PÁGINA ANTERIOR.
- PRÓXIMA PÁGINA.

A ação principal deve ser grande e protegida contra acionamento acidental. O diagnóstico será automático; botões não selecionarão canais individualmente na operação normal.

## Layout sugerido — landscape
Faixa superior: GS-NEWGEN, estado da ECU, tensão de alimentação e corrente.
Área central: grade de 50 pontos, páginas com 25 pontos cada (01–25 e 26–46 + CH/CL/A/B), cada célula mostra identificador, tensão e estado.
Rodapé: progresso da varredura, botão/indicação de iniciar ou parar e mensagem de segurança.

## Critérios de legibilidade
- Fundo escuro e alto contraste.
- Verde apenas para faixa validada; amarelo para referência ainda não validada; vermelho para falha confirmada.
- Não usar verde para leituras sem limites min/max validados.
- Fonte numérica tabular e unidade V sempre visível.
- Exibir "LIMITE NÃO VALIDADO" quando houver apenas referência de bancada.
- Evitar animações que reduzam a taxa de atualização ou dificultem leitura.

## Próximo passo
Quando o modelo real for escolhido, confirmar controlador, interface, pinout, orientação e backlight; então atualizar platformio.ini e criar o driver de tela definitivo.
