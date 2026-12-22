# GS-NEWGEN — plano preliminar de GPIO e SPI (ESP32-WROOM-32)

## GPIO já definidos no protótipo TFT atual
| Função | GPIO | Observação |
|---|---:|---|
| SPI SCLK | 18 | barramento compartilhado, validar TFT_eSPI |
| SPI MISO | 19 | compartilhado |
| SPI MOSI | 23 | compartilhado |
| TFT CS | 27 | dedicado |
| TFT DC | 26 | dedicado |
| TFT RESET | 25 | dedicado |
| Botão iniciar | 32 | entrada com pull-up |
| Botão próxima página | 33 | entrada com pull-up |
| Botão informações | 4 | usar apenas provisoriamente: GPIO4 é pino de strapping; mover no projeto final |

## Sete ADS8688 — recomendação
Não fixar sete GPIOs de CS diretamente antes de confirmar todos os periféricos. Avaliar um decodificador 3-para-8 (ex.: 74HC138) com três GPIOs de endereço e um ENABLE dedicado; cada saída seleciona um ADS8688, mantendo CS individual ativo-baixo. A lógica deve garantir todos os CS inativos durante reset/boot e quando TFT estiver selecionada.
Alternativamente, expansor GPIO com reset e estado seguro, após análise de latência e falhas.

## Proposta de sinais do decodificador (ainda não alocar números GPIO)
- ADC_SEL0..2: três saídas ESP32.
- ADC_CS_ENABLE: uma saída ESP32, com pull-up/pull-down externo para estado desabilitado durante boot.
- Y0..Y6: CS individuais dos sete ADS8688.
- Y7: reservado.
- TFT_CS permanece dedicado.

## Cuidados ESP32
- GPIO34–39 são somente entrada e não têm pull-up/pull-down interno.
- GPIO0, 2, 5, 12 e 15 têm funções de strapping; evitar cargas que possam alterar o boot.
- GPIO6–11 são usados pela flash interna; não utilizar.
- Confirmar disponibilidade de GPIO16/17 conforme módulo/placa específica e periféricos.
- Botão em GPIO4 não é escolha definitiva; considerar remapeamento.
- Garantir GND comum, níveis lógicos compatíveis e desacoplamento local.

## SPI compartilhado
SCLK/MOSI/MISO podem ser compartilhados entre TFT e ADCs se o display e o driver permitirem; cada CS deve ficar inativo quando o outro periférico operar. Validar modo SPI, frequência, transações e timing com o controlador TFT exato e o ADS8688.
Nunca assumir que a TFT atual usa o mesmo controlador até identificar o módulo comprado.

## Limites
Este é plano de arquitetura, não pinout liberado para montagem. Não ligar ECU ou placa real com base apenas neste documento. Confirmar esquemático da placa ESP32, datasheets e medir sinais no protótipo.
