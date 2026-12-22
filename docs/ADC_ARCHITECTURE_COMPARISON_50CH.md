# Comparativo de arquitetura de aquisição — 50 entradas DC

## Objetivo
Comparar duas arquiteturas candidatas para 50 pontos DC lidos sequencialmente. Nenhuma foi liberada para compra ou fabricação.

## Opção A — ADC multiplexado integrado (ADS8688)
- 7 × ADS8688 = 56 entradas disponíveis; 50 usadas e 6 reservas.
- 16 bits, até 500 kSPS agregados por dispositivo.
- 8 canais multiplexados por dispositivo.
- SPI; 1 MΩ de impedância resistiva de entrada.
- Faixa de entrada selecionável até 0–10,24 V; sinais de até 28 V exigem front-end externo.
- Proteção interna especificada até ±20 V não cobre a faixa máxima de 28 V e não substitui proteção externa.
- Menor dependência de multiplexadores externos e melhor integração por canal, mas sete ADCs e suas fontes/referências/layout aumentam custo e área.

Fonte primária: TI ADS8688 datasheet SBAS582C:
https://www.ti.com/lit/ds/symlink/ads8688.pdf

## Opção B — multiplexadores externos + ADC de 4 canais (conceito)
Topologia conceitual:
50 entradas -> front-end individual -> quatro bancos 16:1 -> quatro saídas analógicas -> ADC de quatro entradas single-ended -> ESP32.

Possível candidato para estudo:
- 4 × CD74HC4067-Q1 (cada um 16:1; 64 caminhos totais) operando com sinais já condicionados e limitados à faixa permitida.
- ADS1115 como ADC de quatro entradas single-ended, até 860 SPS, via I2C.
- 50 pontos distribuídos nos quatro bancos (13+13+13+11).
- Quatro saídas dos muxes conectadas às quatro entradas single-ended do ADC.
- Endereços de seleção dos quatro muxes compartilhados; habilitação e temporização coordenadas pelo firmware.

Atenção: CD74HC4067-Q1 tem resistência ON, capacitância e correntes de fuga que podem introduzir erro. O valor máximo de fuga informado na documentação é relevante para fontes de alta impedância. Um divisor de alta impedância ligado diretamente a mux pode apresentar erro inaceitável. Buffer por canal ou front-end de baixa impedância pode aumentar custo e carga no pino sob teste. A topologia deve ser simulada e medida, não presumida.

ADS1115 tem taxa máxima de 860 SPS; uma varredura de 50 canais requer pelo menos 50 conversões, além de tempo de acomodação e descarte de conversões após comutação. A taxa real de atualização será medida.

Fontes primárias:
- TI CD74HC4067-Q1: https://www.ti.com/product/CD74HC4067-Q1
- TI ADS1115: https://www.ti.com/product/ADS1115

## Comparação preliminar

| Critério | 7 × ADS8688 | 4 × 4067-Q1 + ADS1115 |
|---|---|---|
| Canais disponíveis | 56 | 64 caminhos de mux; 4 entradas ADC |
| Resolução nominal ADC | 16 bits | 16 bits |
| Taxa nominal | Muito superior à exigência DC | Até 860 SPS no ADC |
| Impedância/fuga | Entrada 1 MΩ especificada | Mux leakage/Ron precisam ser avaliados |
| Complexidade analógica | Front-end por entrada; sem mux externo | Front-end + muxes + possível buffer |
| Complexidade firmware | SPI, múltiplos CS | I2C + endereços de mux + settling |
| Custo/área | Potencialmente maior | Potencialmente menor, mas buffers podem anular economia |
| Risco principal | Custo e alimentação/layout | Erro por fuga, settling, crosstalk e carga da fonte |

## Recomendação de engenharia
Não escolher somente pelo número de canais ou preço unitário. Para instrumento de diagnóstico, a prioridade é não perturbar a tensão da ECU e manter erro repetível em toda a faixa 0–28 V.

Executar prova de conceito em uma placa de 4 a 8 canais para a opção de mux externo e comparar com um canal ADS8688. Medir:
1. Erro em 0,5; 1; 3,3; 5; 6; 12; 18,1; 24 e 28 V.
2. Impedância efetiva vista pela ECU.
3. Fuga e offset em canal aberto.
4. Crosstalk entre canal selecionado e não selecionados.
5. Tempo de acomodação e necessidade de descartar amostras.
6. Deriva térmica e repetibilidade.
7. Tempo total de varredura de 50 entradas.

## Decisão atual
Manter ADS8688 como referência de desempenho e a solução CD74HC4067-Q1 + ADS1115 como alternativa de custo para prototipagem. Não congelar BOM nem PCB antes dos ensaios comparativos.
