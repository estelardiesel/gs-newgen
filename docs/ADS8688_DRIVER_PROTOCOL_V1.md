# Driver ADS8688 — estado do protocolo V1

## Referência
Texas Instruments ADS8684/ADS8688 datasheet SBAS582C:
https://www.ti.com/lit/ds/symlink/ads8688.pdf

## Protocolo documentado
- A seleção manual MAN_Ch_n usa palavras: CH0 C000h, CH1 C400h, CH2 C800h, CH3 CC00h, CH4 D000h, CH5 D400h, CH6 D800h, CH7 DC00h.
- O comando MAN_Ch_n deve ser transmitido em um quadro completo de 32 SCLK.
- O comando é executado no próximo CS falling edge.
- A conversão do canal selecionado é disponibilizada no quadro seguinte; NO_OP=0000h mantém o modo selecionado.
- Program register access exige no mínimo 24 SCLK; não confundir com quadros de conversão de 32 SCLK.

## Implementação adicionada
- ads8688_driver.h: abstração de barramento e driver independente da plataforma.
- ads8688ManualChannelCommand(): gera comando MAN_Ch_n e valida canal.
- readChannel(): envia seleção manual e depois NO_OP para obter a conversão do canal selecionado.
- test_ads8688_commands.cpp: valida palavras de comando e limites de canal.
- GitHub Actions compila e executa o teste nativo.

## O que ainda não está implementado/aprovado
- Adaptador físico ESP32 SPI e gestão de CS.
- SPI mode, frequência e setup/hold finais conforme tabela de timing do datasheet.
- Mapeamento dos GPIOs para sete CS e TFT; evitar conflito de barramentos.
- Formato SDO e seleção de range por canal.
- Inicialização/reset e readback de registradores.
- Teste com osciloscópio/analisador lógico e ADS8688 físico.

## Observação importante
O driver é uma camada de protocolo/teste, não firmware pronto para conectar a ECU. O resultado de conversão deve ser confirmado contra o datasheet e o hardware real antes da integração.
