# Arquitetura de software V1

## Princípio
Uma única fonte de verdade: DiagnosticSnapshot produzido pelo motor de diagnóstico. TFT e interface web são consumidores separados desse modelo.

## Firmware
- C++ no ESP32-WROOM-32.
- PlatformIO com Arduino framework para acelerar a implementação.
- TFT local com TFT_eSPI no protótipo; avaliar LVGL quando layout/navegação estiverem estabilizados.
- Aquisição ADC isolada da UI.
- Motor de diagnóstico isolado de TFT e web.
- Máquina de estados de alimentação e teste com estado seguro por padrão.

## Web companion
- HTML/CSS/JavaScript responsivo servido localmente pelo ESP32 em etapa posterior.
- Acessível por celular ou PC na rede local/AP do aparelho.
- Não é renderizada diretamente na TFT.
- Sem comandos web para energizar ECU na V1.
- Wi-Fi não pode interromper aquisição, monitoramento ou proteção.

## Modelo comum
firmware/include/measurement_model.h define leituras e snapshot.
firmware/include/diagnostic_engine.h avalia apenas limites explicitamente validados.

## Estado atual
O firmware TFT existente e o painel web em web/dashboard são protótipos com valores fictícios/sem conexão. Nenhum está ligado a ADC ou ECU real.

## Próxima integração
1. Implementar drivers ADC e front-end elétrico validado.
2. Criar serviço de aquisição que preencha DiagnosticSnapshot.
3. Ligar a TFT ao snapshot.
4. Expor snapshot via HTTP/JSON para o painel web.
5. Testar com fonte de bancada antes de conectar ECU.
