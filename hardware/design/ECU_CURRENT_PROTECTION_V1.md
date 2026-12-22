# Proteção de corrente da saída ECU — requisito V1 (revisão de componente)

## Decisões do projeto
- Alimentação ECU: 24 V regulados.
- Entrada Jack do testador: 24–30 V DC.
- Ajuste de corrente interno e fixo; sem potenciômetro para operador.
- Corte e limitação devem funcionar em hardware, independentemente do ESP32.
- Corrente observada em bancada: cerca de 140 mA; não é máximo universal nem inclui necessariamente inrush.

## Componente candidato principal
Texas Instruments TPS2662x, especialmente variante de latch-off (avaliar TPS26620/TPS26622/TPS26624 conforme requisitos de proteção de polaridade na saída).
Dados publicados pela TI:
- Entrada operacional 4,5–60 V.
- Limite ajustável de 25 mA a 880 mA.
- RON total típico 478 mΩ.
- Monitoramento analógico IMON, falha, soft-start e proteção térmica.
- Variantes TPS26620/22/24 com latch-off; TPS26621/23/25 com auto-retry.
Fonte: https://www.ti.com/product/TPS2662
Datasheet: https://www.ti.com/lit/ds/symlink/tps2662.pdf

O TPS2662x é candidato mais compatível com carga observada de 140 mA do que TPS2660 (mínimo 100 mA e faixa até 2,23 A) ou TPS2663 (mínimo 600 mA). A exatidão de ±5% divulgada pela TI é especificada no ponto de 880 mA; não presumir a mesma precisão em torno de 140–200 mA sem verificar a tabela completa do datasheet.

## Estratégia de falha
Preferir variante de latch-off para curto/sobrecorrente persistente, com rearme deliberado pelo operador após inspeção. Confirmar no datasheet a configuração exata de MODE/ILIM e comportamento de falha antes do esquemático.
O ESP32 lê IMON/FLT para exibir corrente/erro, mas não é responsável pelo corte. A saída deve ficar desligada durante boot/reset e falha de firmware.

## Não fixar ainda o valor de corrente
Não escolher 180, 200 ou qualquer outro valor antes de:
1. Medir corrente em regime de várias ECUs GS.
2. Registrar pico de partida/inrush e duração.
3. Verificar estados operacionais distintos.
4. Medir a tolerância real do limite programado no TPS2662 na faixa pretendida.
5. Testar curto e sobrecarga com carga eletrônica/fonte de teste, sem ECU conectada.

Definir o limiar com margem sobre a maior corrente normal observada, mas abaixo do limite seguro para chicote/conector/ECU. Se o erro de limite do eFuse em baixa corrente não permitir janela adequada, usar comparador/sensor de corrente externo de precisão ou outro circuito dedicado.

## Perda de tensão
Com RON típico de 478 mΩ, em 140 mA a queda estimada no caminho interno é:
Vdrop = 0,14 A × 0,478 Ω ≈ 0,067 V.
Dissipação típica:
P = I²R ≈ 9,4 mW.
Valores típicos; validar máximo de RON, temperatura e tolerâncias do datasheet.

## Requisitos de validação
- Testar regulação 24 V na entrada do testador a 24 V e 30 V.
- Confirmar queda de tensão no eFuse e no chicote.
- Confirmar corrente de disparo em temperatura mínima/ambiente/máxima.
- Confirmar latch-off e rearme.
- Confirmar ausência de auto-religamento repetitivo em curto persistente.
- Testar com carga eletrônica, não com ECU real, antes da integração.
- Confirmar que falha no MCU não impede corte.
