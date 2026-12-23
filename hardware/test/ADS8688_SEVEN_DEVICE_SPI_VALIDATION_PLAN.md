# Plano de verificação — interconexão SPI de sete ADS8688 (Rev A)

## Objetivo
Validar decoder CS, mux SDO e distribuição bufferizada de SCLK/SDI antes de conectar os front-ends analógicos.

## Instrumentação
- Fonte de bancada regulada e limitada em corrente.
- Osciloscópio com sondas adequadas e mola de terra curta.
- Analisador lógico com pelo menos 6 canais.
- Firmware de teste que emite padrões conhecidos e registra raw frames.
- Placa de teste com footprints de buffer/mux/decoder e jumpers de configuração.

## Casos
| ID | Teste | Critério |
|---|---|---|
| SPI-01 | Reset/boot sem MCU inicializado | Todos os CS inativos |
| SPI-02 | Decoder desabilitado | Nenhum CS baixo |
| SPI-03 | Endereço 0–6 | Apenas ADC selecionado recebe CS baixo |
| SPI-04 | Endereço 7 | Nenhum ADC selecionado; posição reservada |
| SPI-05 | Mux SDO | MISO segue apenas SDO selecionado |
| SPI-06 | Seleção alternada ADC1↔ADC7 | Sem glitch nem contenção |
| SPI-07 | SCLK/SDI a 1 MHz | Setup/hold e níveis válidos no ADC mais distante |
| SPI-08 | Aumento gradual de clock | Sem corrupção; registrar margem |
| SPI-09 | 100.000 transações | Zero erro de comunicação não explicado |
| SPI-10 | 1.000 varreduras completas | 56 canais sem perda/duplicação; tempo registrado |
| SPI-11 | Sequências de power-up | Nenhum CS espúrio; nenhum back-power |
| SPI-12 | TFT atualizando em paralelo | Aquisição não perde deadline de 2 s |

## Registros obrigatórios
- Revisão PCB, MPN dos buffers/decoder/mux e tensão de alimentação.
- Frequência SPI e modo SPI.
- Capturas de CS, SCLK, MOSI, MISO e endereço.
- Temperatura e tensão das fontes.
- Contadores de timeout, CRC/assinatura de frame se aplicável e erros de associação de canal.
- Tempo de varredura mínimo, médio, p95 e máximo.

## Critérios de aprovação
- Um único CS ativo no máximo.
- Nenhuma contenção observável na linha MISO.
- Margem de setup/hold conforme datasheet TI.
- Zero amostras associadas ao ADC/canal errado.
- Tempo máximo de varredura de 50 pontos inferior a 2.000 ms em todas as condições do teste.
- Falhas de comunicação tornam a amostra inválida, nunca preservam um valor antigo como atual.

Status: plano de teste; executar após protótipo de interconexão.
