# Gerenciador de aquisição dos 50 canais — V1

## Escopo
Orquestrar leituras sequenciais de 46 pinos principais + CH + CL + A + B, distribuídos em sete ADS8688. O gerente é independente do hardware SPI e da interface TFT.

## Funcionamento
- start(timestamp): inicia nova varredura se não houver outra ativa.
- step(timestamp, reader): lê um canal por chamada, permitindo que o loop do ESP32 continue atendendo watchdog/interface.
- O endereço ADC é derivado do mapa lógico já definido.
- Publica snapshot somente após 50 leituras bem-sucedidas e dentro de 2.000 ms.
- Qualquer erro de leitura ou timeout aborta a varredura; dados parciais não substituem o último snapshot válido.
- A camada superior deve marcar snapshot anterior como antigo/indisponível após falha, em vez de apresentá-lo como leitura atual.

## Observações de tempo
A meta de 2 s é uma condição de aceitação a validar no hardware. O gerente mede tempo decorrido entre start e conclusão; não garante por si só que a implementação SPI e os filtros cumpram o prazo.

## Testes nativos
- Varredura completa de 50 canais.
- Verificação dos índices inicial/final.
- Falha SPI no meio da varredura.
- Timeout superior a 2.000 ms.
- Garantia de que snapshot parcial não é publicado.

## Integração pendente
- Adaptador IChannelReader sobre Ads8688Driver.
- Confirmar temporização real do comando manual e frame de leitura no datasheet e osciloscópio.
- Integração com health gate: só iniciar aquisição quando diagnosticsAllowed().
- Conversão de rawCode em volts após confirmar range/formato SDO.
- Atualização TFT desacoplada da aquisição.
