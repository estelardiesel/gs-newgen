# GS-NEWGEN — alimentação principal 24–30 V DC (Power Rev B)

## Faixa de entrada definida para projeto
- Tensão mínima de operação na entrada: 24 V DC.
- Tensão máxima contínua de projeto: 30 V DC.
- O circuito deve operar continuamente em toda a faixa de 24–30 V.
- 30 V é limite contínuo de projeto, não limite de surto nem tensão máxima absoluta de sobrevivência.
- Transientes acima de 30 V, polaridade reversa, ESD e eventos de conexão/desconexão precisam de proteção coordenada e ensaios específicos.

## Arquitetura funcional
J_PWR (24–30V_IN)
 -> fusível/proteção de sobrecorrente
 -> proteção de polaridade reversa
 -> TVS e filtro de entrada coordenados
 -> conversor buck primário com ampla faixa de entrada
 -> trilhos locais regulados:
    +5VA_ADC para alimentação analógica dos ADS8688
    +3V3_DIG para ESP32, lógica e interface digital
    V_TFT conforme o módulo TFT 3,5" escolhido.

## Critérios de seleção do estágio de potência
1. A tensão máxima de operação recomendada do controlador/buck deve exceder 30 V com margem; não usar componente cuja tensão nominal seja exatamente 30 V.
2. Considerar controlador/conversor com rating de entrada de 60 V como ponto de partida preferencial, sujeito à análise de transientes e tensão de clamp real.
3. MOSFETs, diodos, capacitores, resistores de sensing e demais componentes do caminho de entrada devem ter ratings coordenados com o maior clamp e derating térmico.
4. O TVS deve ter VRWM acima da tensão contínua máxima real e tensão de clamp suficientemente baixa para proteger o restante do circuito na corrente de surto prevista. Não escolher apenas por "TVS de 30 V".
5. O fusível deve coordenar com a corrente de entrada, energia de falha e capacidade de interrupção da fonte.
6. O filtro EMI não pode comprometer estabilidade do conversor; verificar amortecimento e layout.
7. Se o adaptador de 24 V puder produzir overshoot ou tolerância acima de 30 V, medir/obter sua especificação antes de selecionar TVS.

## Nota sobre o ambiente
O GS-NEWGEN é alimentado por adaptador externo de 24 V, não diretamente pelo barramento elétrico do veículo. Não assumir automaticamente todos os ensaios de load dump automotivo; definir o ambiente real do adaptador e do cabo. Se o instrumento vier a ser alimentado por fonte veicular, será necessária revisão de proteção para transientes automotivos severos.

## Trilhos de saída
- +5VA_ADC: alimentar AVDD dos ADS8688 de acordo com datasheet e com regulagem/filtragem apropriadas.
- +3V3_DIG: ESP32, lógica e IOVDD/DVDD conforme pinout e datasheet dos ADCs.
- V_TFT: definir pelo módulo específico, incluindo backlight.
- Prever power-good/reset e supervisão de subtensão/sobretensão conforme arquitetura.

## Retornos
- Correntes pulsantes do conversor e do backlight devem ter caminhos curtos e não atravessar o retorno analógico.
- GS_GND_REF entra por conexão dedicada ao domínio analógico conforme estratégia de aterramento.
- Alimentação própria não implica isolamento galvânico.

## Testes necessários
- Operação contínua em 24 V, tensão nominal do adaptador e 30 V.
- Medir ripple, regulação, partida, desligamento e brownout.
- Aplicar carga máxima calculada em cada trilho.
- Verificar temperatura de CI, indutor, diodo/MOSFET e TVS.
- Testar polaridade reversa e eventos de surto com equipamento apropriado, em bancada controlada.
- Medir ruído acoplado aos canais ADC.
- Não conectar GS real até validar fonte e front-end separadamente.

## Estado
Faixa contínua 24–30 V registrada como requisito de projeto. MPNs, valores de TVS, fusível, buck, indutor e capacitores ainda não liberados; dependem de fonte/adaptador real, orçamento de potência e envelope de transientes.
