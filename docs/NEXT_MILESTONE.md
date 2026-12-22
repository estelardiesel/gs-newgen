# Próximo marco de engenharia — GS-NEWGEN

## Objetivo
Estabelecer uma base de software testável enquanto a seleção do módulo TFT e dos ADCs permanece em aberto.

## Entregue nesta etapa
- Especificação TFT 3,5" sem touch.
- Layout e navegação por quatro botões físicos.
- Orçamento preliminar de GPIO.
- Teste nativo do agendador de 50 entradas.
- Workflow GitHub Actions para compilar/executar o teste nativo.

## Não concluído
- Não há build PlatformIO confirmado neste ambiente.
- Não há teste de hardware ESP32/TFT.
- Não há driver físico de ADC.
- Não há front-end analógico aprovado para ligação à ECU.
- O arquivo SPICE atual é um modelo ideal de divisor, não uma validação completa de proteção.

## Gates antes de conectar ECU
1. Modelo exato de TFT e datasheet aprovados.
2. ADC e front-end selecionados por orçamento de erro.
3. Esquemático e PCB revisados.
4. Testes de fonte de bancada em todos os 50 canais.
5. Calibração, crosstalk, acomodação e falhas validados.
6. Proteção de alimentação 24 V e corte de sobrecorrente independentes do firmware.
7. Revisão final de segurança e documentação do chicote.
