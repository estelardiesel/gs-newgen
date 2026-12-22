# Árvore de alimentação V1 — GS-NEWGEN

## Requisitos definidos
- Entrada externa do testador: Jack DC, faixa pretendida 8–30 V.
- Saída de alimentação da ECU: 24 V nominal, circuito separado.
- Corrente observada da ECU em bancada: aproximadamente 140 mA; não é limite máximo garantido.
- ESP32-WROOM-32 e lógica 3,3 V.
- Sete ADS8688 com trilho AVDD de 5 V e DVDD conforme datasheet.
- TFT 3,5" SPI sem touch, módulo exato ainda não selecionado.

## Blocos de energia propostos
1. Jack -> proteção contra inversão de polaridade, surtos e sobrecorrente de entrada.
2. Barramento protegido -> conversor DC/DC dimensionado para operar em toda faixa 8–30 V.
3. Trilho analógico regulado de 5 V para os ADCs, com baixo ruído e desacoplamento local.
4. Trilho digital de 3,3 V para ESP32 e lógica; dimensionar picos de corrente do módulo ESP32 e backlight TFT.
5. Saída ECU de 24 V: etapa dedicada com regulação, limitação de corrente em hardware, medição e desligamento físico independente do ESP32.

## Questão essencial: Jack 8–30 V e saída 24 V
Se a saída da ECU precisa permanecer em 24 V regulados mesmo com entrada de 8 V, será necessário conversor boost/buck-boost dedicado. Se a saída for a tensão da fonte externa, ela não será 24 V regulados. Não ligar o Jack diretamente à ECU.

## Corrente ECU
Os 140 mA são observação de bancada. O limite de projeto deve considerar partida, variação entre módulos, tolerância, temperatura e condição de falha. O corte deve ser hardware independente; firmware apenas monitora e pode solicitar desligamento adicional.

## ADS8688
- Não alimentar sete ADCs pelo pino 3V3 do DevKit.
- Dimensionar trilho AVDD 5 V, DVDD e referências conforme datasheet TI.
- Desacoplamento local por CI e por pino de alimentação.
- Verificar ripple, ruído, dissipação, sequência de alimentação e retorno de corrente.
- Não assumir que uma única fonte compartilhada sem filtragem atende ao desempenho de medição.

## Retornos e aterramento
Definir no esquemático o caminho de retorno analógico, retorno digital e GND do chicote GS. Evitar separar planos de modo a interromper corrente de retorno. Confirmar se medições serão referenciadas ao GND da ECU e evitar loops entre fonte de bancada, ECU e testador.

## Pendências
1. Confirmar se 24 V regulados na saída ECU são necessários em toda a faixa 8–30 V do Jack.
2. Definir proteção de entrada e conversores após orçamento de potência.
3. Obter consumo máximo do módulo TFT exato e dos sete ADCs.
4. Calcular dissipação e margem térmica.
5. Revisar datasheet e recomendações de layout TI.
6. Validar a alimentação com carga eletrônica antes de conectar ECU.
