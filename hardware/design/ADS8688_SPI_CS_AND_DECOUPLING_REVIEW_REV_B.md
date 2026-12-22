# GS-NEWGEN — revisão de arquitetura do ADC e chip-select (Rev B)

## Referência oficial
TI ADS8684/ADS8688 datasheet SBAS582C, revisão C:
https://www.ti.com/lit/ds/symlink/ads8688.pdf

## Correções e decisões para a placa piloto
- O ADS8688 usa TSSOP-38 (DBT), com terminais expostos e soldáveis manualmente.
- Pino 38: CS ativo em nível baixo.
- Pino 37: SCLK.
- Pino 36: SDO.
- Pino 1: SDI.
- Pino 2: RST/PD ativo em nível baixo.
- Pino 3: DAISY; definir modo standalone conforme tabela de modos no datasheet.
- Pino 4: REFSEL ativo em nível baixo habilita referência interna.
- Pino 9 e pino 30: AVDD.
- Pino 34: DVDD.
- Pinos AGND/DGND/REFGND devem seguir exatamente a estratégia de plano de terra do datasheet.

## Decodificador de seleção
A proposta 74HC138 é preliminar e pode gerar sete CS ativos baixos a partir de três bits de endereço, com enable ativo alto. Antes de aprovar:
1. Manter enable baixo durante power-up/reset.
2. Desabilitar decoder antes de alterar A/B/C.
3. Alterar endereço, aguardar settling/propagação.
4. Reabilitar decoder para selecionar exatamente um ADC.
5. Desabilitar novamente após a transação.
6. Verificar no osciloscópio que nunca há dois CS baixos simultaneamente.
7. Confirmar níveis lógicos e margens com VCC do decoder e IOVDD do ADS8688.
8. Confirmar comportamento de SDO quando CS está inativo; se não ficar em alta impedância, não compartilhar MISO sem buffers tri-state por dispositivo.

O sinal CS também inicia a conversão na borda de descida; portanto, glitches de seleção podem iniciar conversões indesejadas. A sequência de seleção deve ser tratada como requisito funcional crítico.

## SPI e aquisição
O canal a converter é selecionado na transação anterior; a queda de CS inicia a conversão do canal previamente selecionado. O driver deve implementar e testar explicitamente esse pipeline, conforme protocolo serial do datasheet. Não assumir que um único frame seleciona e retorna imediatamente a mesma amostra sem latência.
A sequência exata de clocks, comandos, bits de dados e tempos deve ser implementada a partir do diagrama SPI/timing do datasheet e validada com analisador lógico.

## Desacoplamento por ADS8688
- AVDD: 1 µF X7R próximo a cada pino de alimentação, além de pelo menos 10 µF local conforme recomendação de alimentação.
- DVDD: mínimo 10 µF X7R muito próximo ao pino DVDD.
- REFCAP: seguir valor mínimo e arranjo recomendado no datasheet para referência interna; o layout de referência recomenda 1 µF + 22 µF próximos, sem vias entre pino e capacitores.
- REFIO: 10 µF próximo ao pino quando a referência interna estiver habilitada.
- Usar capacitores 0805/1210 quando necessário; a prioridade é atender valores e derating, não forçar 0805 se capacitância efetiva for insuficiente.
- Evitar vias entre os pinos e capacitores de desacoplamento conforme layout TI.
- Um plano GND dedicado contínuo é fortemente recomendado; manter sinais analógicos e referência afastados das linhas digitais.

## TSSOP-38 e montagem manual
ADS8688 DBT TSSOP-38 atende à exigência de terminais visíveis. Footprint deve ser criado/verificado contra desenho mecânico TI; incluir courtyard generoso e acesso para inspeção/retrabalho. Não substituir por outro encapsulamento.

## Limites do piloto
A PILOT-ADC8 terá um ADS8688 e oito entradas. Validar:
- alimentação e referência;
- reset/power-down;
- modo standalone;
- SPI/CS e pipeline de conversão;
- MISO e integridade de sinais;
- leitura calibrada com fonte de bancada;
- varredura repetida;
antes de replicar sete dispositivos.

## Estado
Revisão técnica documental. Ainda não é esquemático fechado nem liberação de PCB.
