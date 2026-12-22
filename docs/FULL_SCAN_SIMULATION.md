# Integração do driver com a varredura completa — teste nativo

## Implementação
Ads8688ChannelReader implementa IChannelReader e encaminha o endereço lógico (device, channel) ao Ads8688Driver.

## Teste integrado
test_full_scan_simulation.cpp exercita:
- Inicialização do barramento simulado.
- Driver ADS8688.
- Adaptador de canal.
- Mapeamento lógico dos 50 canais em sete ADCs.
- Publicação de snapshot completo.
- Verificação de todos os canais válidos e prazo de varredura.

Os valores digitais são artificiais, e o tempo é injetado pelo teste. Este teste não mede a velocidade real do ESP32, nem valida o protocolo elétrico ou a sequência temporal do ADS8688 real.

## Mapa de canais
Com o mapeamento atual por ordem:
- entradas 0–45: pinos físicos 01–46;
- 46: CH;
- 47: CL;
- 48: A;
- 49: B;
- dispositivos 0–5 usam oito canais cada; dispositivo 6 usa canais 0 e 1.
Confirmar esse mapeamento com a tabela física de pinagem aprovada antes de fabricação.

## Pendências para hardware
- Validar comando/retorno do pipeline no datasheet e no osciloscópio.
- Definir SPI mode e frequência.
- Definir GPIO CS dos sete ADCs sem conflitos com TFT/bootstraps.
- Implementar timeout real de transação e watchdog.
