# Seleção dos ADS8688 com decodificador — V1

## Lógica
O 74HC138 possui saídas ativas em nível baixo. Y0..Y6 selecionam os sete ADCs; Y7 fica reservado. A aplicação controla três bits de endereço e habilitação do decodificador.

## Sequência segura
1. Desabilitar decoder (todos CS inativos).
2. Atualizar endereço A/B/C.
3. Habilitar decoder para selecionar exatamente um ADC.
4. Executar uma transação SPI de 32 clocks.
5. Finalizar SPI e desabilitar decoder.
6. Nunca deixar ADC selecionado durante acesso à TFT.

## Hardware obrigatório
- Resistores externos para manter decoder desabilitado durante reset/boot.
- Confirmar alimentação e níveis lógicos do 74HC138 (preferir variante compatível com lógica 3,3 V; verificar VIH/VIL na tensão escolhida).
- Verificar se CS dos ADCs tolera a lógica e o tempo de subida/descida.
- Garantir TFT_CS inativo durante transações ADC e todos CS ADC inativos durante transações TFT.
- Confirmar que o decodificador e o barramento não criam glitch durante troca de endereço.

## Limitação
O módulo DecodedAds8688Bus é uma abstração de firmware. O adaptador físico ESP32 SPI ainda não está ligado nem validado. A implementação deve confirmar o enquadramento real do ADS8688: comando de 16 bits transmitido no quadro de 32 clocks e leitura do SDO, incluindo o pipeline do dispositivo, conforme datasheet e ensaio.
