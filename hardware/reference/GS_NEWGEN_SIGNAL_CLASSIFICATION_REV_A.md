# GS-NEWGEN — classificação elétrica preliminar dos pontos conhecidos (Rev A)

## Objetivo
Classificar os 36 pontos externos disponíveis na referência GS-PRO-1.0 antes de escolher front-end, proteção, faixa ou firmware. Esta matriz é uma triagem de engenharia, não pinout universal nem liberação de ligação.

## Classes e tratamento requerido
| Classe | Pontos de referência | Tratamento preliminar | Bloqueio |
|---|---|---|---|
| CAN-H / CAN-L | A1 / A4 | Dois canais de tensão de alta impedância, retorno comum validado; medir simultaneamente; sem terminação adicional | Validar referência e níveis na variante GS |
| Alimentação linha 30 | A8 / A11 | Medição de presença/tensão por entrada protegida dedicada; não carregar a alimentação | Definir faixa/transientes e ligação segura |
| Alimentação linha 15 | A14 | Idem linha 30 | Idem |
| Terras do módulo | A2 / A5 | Medir diferença/queda em relação ao retorno de referência com entrada apropriada; não usar como GND de sinal automaticamente | Definir topologia de retorno |
| Terra de sensores | B20 / B28 / B30 | Medição de queda/continuidade apenas com método de alta impedância apropriado | Definir ponto de referência e teste |
| Terra/retorno de solenoides | B7 / B12 / B35 | Sinal de chaveamento/low-side potencialmente dinâmico; requer análise de transientes | Osciloscópio e perfil de comando |
| K-line | A10 | Linha de comunicação; medição de tensão estática não caracteriza comunicação | Proteção e classificação de interface |
| Tacógrafo/comunicação | A7 / B6 | Sinal de comunicação ou pulso; requer largura de banda e proteção adequadas | Identificar protocolo e forma de onda |
| Velocidade/rotação | B1 / B31 / B43 / B45 | Sinais de sensor/pulso; amostragem lenta de tensão pode não capturar frequência/duty | Identificar amplitude, frequência e sensor |
| Sensores analógicos | B16 / B19 / B27 / B29 / B34 | Canais analógicos de alta impedância, após caracterizar faixa e impedância | Confirmar sensor, alimentação e retorno |
| Alimentação de sensor | B18 / B38 | Monitorar linha de alimentação, sem carregar sensor | Confirmar valor nominal e transientes |
| Comandos de solenoide | B2–B5 / B17 / B37 / B42 / B44 / B46 | Pode ser PWM, low-side ou chaveamento; não inferir tensão DC a partir do valor de referência | Caracterizar com osciloscópio e carga adequada |

## Sobre valores de referência
Os valores do CSV de origem (por exemplo, 4,3 V, 18,7 V, 24 V) são leituras de referência, não limites min/max nem garantias de estado lógico. Alguns valores para CAN-H/L não correspondem necessariamente aos níveis típicos de um barramento CAN; preservar os números como histórico, mas não usá-los como especificação de projeto sem confirmar método de medição, referência, estado do barramento e variante.

## Consequências para o hardware
1. Não aplicar automaticamente o divisor 0–28 V a todos os sinais.
2. Não medir pulsos/solenoides com filtro RC lento sem conhecer a largura de banda necessária.
3. Não instalar terminação de 120 Ω no equipamento de medição passiva.
4. Não unir terras de sensores, terras de potência, AIN_GND e GND digital sem diagrama de retorno aprovado.
5. Para CAN-H/L, reservar dois canais simultâneos e uma referência de medição definida; medir tensões individuais não equivale a decodificar CAN.
6. O firmware deve armazenar classe do ponto, modo de aquisição, escala e unidade, e não apresentar um simples valor DC como diagnóstico completo quando o sinal for pulsado/comunicação.

## Dados para avançar
- Variante e número de peça da GS usada como referência.
- Condição de teste: módulo energizado/desenergizado, CAN recessivo/dominante, solenoides comandados ou inativos.
- Capturas de osciloscópio de K-line, tacógrafo, sensores de rotação e comandos de solenoide.
- Método e ponto de referência usados para medir as tensões do CSV original.

## Estado
Triagem preliminar concluída para 36 pinos referenciados. Os 12 pontos principais ainda ausentes e AUX_A/B seguem pendentes. Não liberar chicote ou conexão à ECU com base apenas nesta matriz.
