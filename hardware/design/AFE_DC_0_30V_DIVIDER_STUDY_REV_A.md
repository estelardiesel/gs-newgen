# GS-NEWGEN — estudo do front-end de tensão DC 0–30 V (AFE-HV Rev A)

## 1. Objetivo e limites
Desenvolver uma célula de entrada para pontos que possam atingir 28–30 V DC, reduzindo a tensão para uma faixa unipolar do ADS8688. Esta é uma proposta de cálculo para protótipo de bancada; não é circuito liberado para conexão à ECU.

Requisitos conhecidos:
- Medição funcional pretendida: 0–28/30 V DC.
- Resolução de apresentação: 0,1 V.
- ADS8688 alimentado com AVDD=5 V.
- Faixa unipolar selecionável do ADS8688: 0–10,24 V ou 0–5,12 V.
- Impedância resistiva de entrada do ADS8688: 1 MΩ conforme especificação do dispositivo.
- Proteção interna de entrada citada pela TI até ±20 V, mas não deve ser tratada como substituta de proteção externa nem como autorização para aplicar 30 V ao pino AIN.

Fonte primária: TI ADS8684/ADS8688 datasheet SBAS582C, https://www.ti.com/lit/ds/symlink/ads8688.pdf. Consultar faixas de entrada, impedância e seção de overvoltage protection.

## 2. Topologia candidata
Conector do ponto → proteção primária externa → resistor série de limitação → divisor resistivo de precisão → clamp secundário de baixa fuga coordenado com o rail ADC → filtro RC local → AINxP do ADS8688.

O retorno do divisor deve ser a referência analógica definida para aquele grupo de sinais. Não conectar indiscriminadamente terra de potência, terra de sensor e AIN_GND.

## 3. Cálculo preliminar do divisor
Para estudar a faixa 0–30 V, usar o range ADC 0–10,24 V. Candidato inicial:
- Rtop = 200 kΩ;
- Rbottom = 100 kΩ;
- Rin_ADC = 1 MΩ (modelo nominal para cálculo; confirmar tolerância/condição no datasheet).

A resistência inferior efetiva é:
Rbottom_eff = 100 kΩ || 1 MΩ = 90,909 kΩ.

Fator de transferência aproximado:
K = 90,909 / (200 + 90,909) = 0,3125.

Logo:
- VIN=30 V → VADC≈9,375 V;
- VIN=28 V → VADC≈8,750 V;
- VIN=24 V → VADC≈7,500 V.

Há margem nominal de 0,865 V até 10,24 V na entrada ADC em 30 V. O cálculo é válido apenas para o modelo nominal de 1 MΩ; tolerância da impedância de entrada, tolerâncias dos resistores, temperatura, corrente de fuga do clamp e carga do filtro alteram o fator real.

Corrente do divisor em 30 V, aproximada: 30 V / 290,909 kΩ = 103,1 µA. Potência em Rtop: aproximadamente 2,13 mW; em Rbottom: aproximadamente 1,06 mW. A potência não é o limitador principal; tensão de trabalho, tolerância, ruído, fuga, falha aberta/curto e transientes são mais importantes.

## 4. Resolução teórica
Com faixa ADC 0–10,24 V e 16 bits:
LSB_ADC = 10,24 / 65536 = 156,25 µV.
Referido à entrada externa pelo fator 0,3125:
LSB_IN ≈ 0,500 mV.

A quantização teórica é muito menor que 0,1 V. Portanto, a apresentação em décimos de volt não é limitada pela resolução nominal do conversor. O erro total será dominado por exatidão do divisor sob carga, referência, offset/gain do ADC, ruído, fuga, temperatura, aterramento e calibração. Não prometer exatidão de 0,1 V apenas porque a tela mostra uma casa decimal.

## 5. Falhas e proteção — pontos que precisam de projeto
- Se Rbottom abrir, o nó ADC pode subir perigosamente; incluir análise de falha única e clamp externo independente.
- Se Rtop abrir, leitura tende a zero/indefinida; firmware deve sinalizar circuito aberto somente se houver método de diagnóstico confiável.
- Se o clamp conduzir em operação normal, cria erro por fuga; selecionar componente de baixa fuga e medir em toda a faixa térmica.
- Um TVS de entrada com capacitância/leakage elevados pode prejudicar sinais de sensores; usar proteção específica por classe.
- Não confiar no OVP interno do ADS8688 como proteção única contra transientes automotivos.
- Definir tensão máxima contínua, pulso transitório, energia e impedância da fonte antes de escolher TVS, diodos, fusível e resistores.
- Garantir que a tensão AIN nunca ultrapasse limites absolutos em condição normal e em falhas previsíveis.

## 6. Filtro RC — dimensionamento ainda aberto
A impedância de Thevenin aproximada do divisor é 200 kΩ || 100 kΩ || 1 MΩ ≈ 62,5 kΩ. Um capacitor de 1 nF no nó ADC produziria polo aproximado de 2,55 kHz; 10 nF produziria cerca de 255 Hz. Esses valores são apenas ilustração matemática, não seleção final.

A escolha deve equilibrar:
- rejeição de ruído e transientes;
- tempo de acomodação do nó;
- impedância dinâmica vista pelo front-end interno do ADS8688;
- corrente de fuga do capacitor/clamp;
- tempo de varredura de todos os canais.

Testar com degraus de 0→30 V e 30→0 V e medir erro após tempos de acomodação. Não adicionar capacitor grande sem verificar settling.

## 7. Calibração e firmware
Cada canal HV deve possuir metadados de classe, faixa ADC, fator de escala, offset, versão de calibração e flags de qualidade. Calibrar com pelo menos dois pontos rastreáveis (zero e ponto alto, por exemplo 20–30 V), idealmente três pontos para avaliar linearidade. Guardar coeficientes por canal e por revisão da placa.

O firmware deve:
- converter código bruto em VADC conforme range selecionado;
- converter VADC em VIN pela curva calibrada;
- manter resolução interna maior que 0,1 V;
- arredondar apenas na apresentação;
- marcar saturação, amostra inválida, timeout e calibração ausente;
- nunca classificar como OK/FAIL sem limites específicos validados para aquele ponto e variante GS.

## 8. Plano de ensaio de bancada
1. Montar apenas um canal AFE-HV em placa piloto.
2. Com fonte limitada em corrente, aplicar 0, 1, 5, 12, 24, 28 e 30 V.
3. Medir simultaneamente VIN no conector e VADC no pino do ADS com instrumento de referência.
4. Verificar linearidade, histerese e repetibilidade em subida e descida.
5. Repetir com temperatura e tensão de alimentação nos extremos previstos.
6. Testar transientes somente com gerador apropriado e proteção já calculada; não usar ECU real como gerador de ensaio.
7. Simular falha de Rbottom aberto, curto do nó e desconexão de referência com fonte limitada.
8. Verificar se o canal não injeta corrente indevida na ECU nem carrega o ponto medido.
9. Validar tempo de acomodação e inclusão na varredura completa.

## 9. Estado e decisão
Rtop=200 kΩ e Rbottom=100 kΩ são apenas valores candidatos de estudo, com cálculo incluindo Rin_ADC nominal de 1 MΩ. Não selecionar BOM, TVS, clamp ou capacitor ainda. A topologia e os valores só serão congelados depois de confirmar impedância real sob modo de entrada escolhido, tolerâncias, limites absolutos, perfil transitório e ensaios em placa piloto.
