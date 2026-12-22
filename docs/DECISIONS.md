# Registro de decisões e pendências

## Confirmado
- Repositório privado: estelardiesel/gs-newgen.
- Controlador inicial: ESP32-WROOM-32.
- Expansão disponível: MRD068A.
- Tela escolhida: TFT 3,5".
- Operação: diagnóstico automático.
- 36 posições físicas independentes.
- Medição pretendida: tensão contínua DC.
- Faixa funcional: até 28 V; maioria dos retornos abaixo de 5 V.
- Alimentação ECU: 24 V nominal.
- Jack de entrada: 8–30 V.
- Corrente observada: cerca de 140 mA; limite preliminar 200 mA, pendente de validação.
- CAN: apenas medição passiva de tensão na V1.
- MCP2515 e transceptor 8945132344 não necessários para a medição passiva.
- Sem acionamento de bobinas na V1.

## Pendências críticas
1. Importar/validar o CSV original de pinagem e confirmar cada posição e função.
2. Confirmar modelo exato da TFT 3,5" (ILI9488 SPI ou outro), tensão lógica e pinagem.
3. Definir conversor buck-boost 8–30 V para 24 V e proteções automotivas.
4. Validar corrente de partida antes de fixar o limite de 200 mA.
5. Definir ADC e front-end por cálculo de erro e ensaio.
6. Calcular divisor considerando impedância real do ADC, proteção e buffer.
7. Estabelecer tolerâncias por pino com leituras repetidas de ECUs funcionais.
8. Verificar com instrumentos se sinais considerados DC não apresentam ripple relevante.
9. Desenhar e revisar esquemático KiCad antes de qualquer conexão à ECU.
