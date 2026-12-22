# Firmware audit — divergências antes da integração de hardware

## Estado observado no repositório
O firmware/src/main.cpp atual é uma interface demonstrativa, explicitamente sem leitura de ECU/ADC e com valores fictícios. Ele usa três botões GPIO (32, 33, 4), não os quatro papéis definidos na arquitetura. Não deve ser tratado como firmware operacional de diagnóstico.

A configuração PlatformIO declara TFT_eSPI, ILI9488 e 480x320 em landscape. O módulo TFT físico ainda não foi identificado; essa configuração é apenas alvo demonstrativo.

## Ações necessárias
1. Manter o demo claramente rotulado como SIMULAÇÃO enquanto não houver integração ADC calibrada.
2. Não usar seus valores de tensão para testar módulos GS.
3. Substituir a navegação de três botões por BACK/NEXT/CONFIRM/START_TEST após congelar GPIOs.
4. Confirmar controlador, resolução, interface e pinout da TFT real antes de liberar configuração TFT_eSPI.
5. Integrar o driver ADS8688 ao hardware adapter somente após revisar sequência SPI, modo, frequência, framing e timing diretamente contra datasheet e osciloscópio.
6. Validar seleção individual CS dos sete ADCs e ausência de contenção MISO.
7. Rodar PlatformIO build e todos os testes nativos em CI antes de marcar release.

## Risco crítico
O driver de software existente é uma camada de abstração e não demonstra que o ADS8688 foi inicializado/configurado corretamente no hardware. A sequência de comandos e aquisição deve ser validada contra o datasheet completo e confirmada em bancada. Não conectar uma GS real nem declarar leituras funcionais antes disso.

## Estado
Auditoria documental adicionada. Nenhum firmware de demonstração é promovido a firmware operacional por esta revisão.
