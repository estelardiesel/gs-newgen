# SPI e alimentação — arquitetura candidata com 7 × ADS8688

## Configuração
- U1–U7: sete ADS8688.
- 8 entradas por dispositivo; 56 canais totais.
- 50 usados: pinos 01–46, CH, CL, A e B.
- 6 reservas: canais 2–7 do U7, conforme mapa lógico atual (índices 50–55).
- ESP32-WROOM-32 como controlador.
- TFT 3,5" SPI sem touch.

## Barramento SPI
Arquitetura inicial: SCLK, MOSI e MISO compartilhados; CS individual para cada ADC.
- Garantir que apenas o dispositivo selecionado conduza MISO.
- Manter CS inativo em reset e boot.
- Controlar transações SPI com mutex/arbiter, pois TFT e ADCs podem compartilhar o periférico SPI.
- Não realizar atualização gráfica dentro da janela crítica de aquisição.
- Confirmar níveis lógicos e temporização nos datasheets e no osciloscópio.
- Avaliar uso de segundo barramento SPI do ESP32 para separar display e ADCs; decisão depende do pinout final.
- Não definir GPIOs de CS definitivos antes de verificar a placa DevKit e todos os periféricos.

## Alimentação
- ADS8688 requer alimentação analógica de 5 V e alimentação digital conforme datasheet.
- Projetar regulador de 5 V com margem para sete ADCs, referência e transientes.
- Gerar trilho digital de 3,3 V para ESP32 e lógica compatível.
- Desacoplamento local por dispositivo e por pino de alimentação, seguindo recomendações TI.
- Separar retorno analógico e retorno digital com estratégia de plano/roteamento definida no PCB; evitar fendas ou caminhos de retorno interrompidos.
- Verificar dissipação, sequência de alimentação, estabilidade do regulador e ruído.
- Não alimentar sete ADCs diretamente de pino 3V3 do DevKit.

## Alimentação externa e ECU
- Jack externo 8–30 V alimenta o próprio testador por conversores apropriados.
- Saída para ECU 24 V deve ser uma etapa separada, protegida e dimensionada.
- Corrente observada da ECU em bancada: até cerca de 140 mA; limite de projeto deve considerar corrente de partida, tolerância e falhas, não apenas valor observado.
- Limite de corrente e desligamento devem existir em hardware independente do ESP32.
- GND e linhas 30/15 devem seguir o chicote/pinout validado.
- Não conectar a ECU real antes de validação elétrica e revisão de segurança.

## TFT e SPI
O módulo TFT ainda não foi comprado. ILI9488 SPI é apenas candidato; não congelar pinos nem velocidade SPI até confirmar módulo, pinout e níveis.
Pode ser preferível usar um SPI para ADC e outro para TFT para reduzir contenção. O compartilhamento só será aprovado após ensaio de integridade e latência.

## Prazo de varredura
Meta total: ≤ 2000 ms para 50 entradas, média de 40 ms por entrada.
O tempo de conversão do ADC é muito menor que esse orçamento; acomodação do front-end, filtragem e troca de dispositivo devem ser medidos.
A TFT deve atualizar após snapshot completo ou em taxa desacoplada da aquisição.

## Pendências antes do esquemático final
1. Selecionar reguladores e calcular dissipação/corrente para sete ADCs.
2. Revisar pinout e requisitos de alimentação ADS8688 no datasheet vigente.
3. Definir SPI0/SPI1 e CS/RESET.
4. Definir referência de medição e domínios de GND.
5. Prototipar um ADC com oito canais condicionados.
6. Medir erro, ruído, crosstalk, acomodação e varredura.
