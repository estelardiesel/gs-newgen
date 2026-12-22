# Simulação de barramento ADS8688 — integração antecipada

## Objetivo
Permitir desenvolver e testar a lógica de driver, coordenação e aquisição antes da chegada dos ADCs físicos.

## Arquivos
- firmware/include/simulated_ads8688_bus.h: implementação determinística de IAds8688Bus.
- tests/native/test_ads8688_driver_sim.cpp: teste de inicialização, leitura, endereços inválidos e falha SPI.

## Limitações explícitas
Esta simulação NÃO modela temporização SPI, níveis elétricos, CS, setup/hold, pipeline real de conversão, ruído, tolerâncias, comportamento analógico ou registradores completos do ADS8688. Os códigos de conversão são padrões sintéticos.
A aprovação dos testes nativos prova apenas a lógica de software exercitada, não valida hardware nem protocolo físico.

## Próxima integração física
Criar adapter ESP32 usando SPIClass/driver SPI, com um CS independente por ADS8688. Antes de fixar GPIOs, fechar o pinout da TFT e dos botões e verificar restrições de boot/strapping do ESP32-WROOM-32. Compartilhar SCLK/MOSI/MISO com TFT apenas se os dispositivos e biblioteca TFT permitirem barramento compartilhado, garantindo CS inativo dos demais periféricos.
