# Nota de engenharia — retorno único GS_GND_REF

O usuário definiu um chicote piloto com oito sinais e um fio de referência GND comum da GS. Essa escolha é mantida na interface externa.

O ADS8688 mede AIN_nP em relação a AIN_nGND. A TI descreve AIN_nGND ligado ao GND e recomenda, quando há diferença de potencial entre sensor/condicionador e ADC, fios separados do AIN_nGND até o terra do sensor/condicionador. AIN_nGND permite faixa de ±0,1 V em relação ao GND do ADC, mas esse valor não deve ser usado como orçamento normal de queda no retorno.

Consequência para o piloto:
- Um único retorno externo pode funcionar se os sinais compartilham a mesma referência de terra da GS e a corrente no retorno for desprezível.
- A PCB deve ter um caminho dedicado de baixa impedância do conector GS_GND_REF ao domínio analógico.
- Os oito pinos AIN_nGND devem ter conexões locais curtas ao AGND conforme a recomendação TI.
- Não encaminhar corrente de display, ESP32, reguladores ou bobinas pelo retorno de medição.
- Medir diferença de potencial entre GS_GND_REF e o GND da fonte de bancada antes de interligar.
- Se os testes mostrarem deslocamento de terra, ruído ou queda, revisar chicote com retornos adicionais por canal/grupo ou isolamento adequado; não mascarar o problema por software.

Fonte: TI ADS868x datasheet SBAS582C, seção 8.3.1 e 8.3.2:
https://www.ti.com/lit/ds/symlink/ads8688.pdf
