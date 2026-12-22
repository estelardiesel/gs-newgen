# Correção de interpretação do front-end ADS8688 — revisão obrigatória

A arquitetura PILOT-ADC8 deve representar cada canal usando o par de pinos AIN_nP e AIN_nGND, conforme o pinout oficial do ADS8688. O sinal externo é single-ended na aplicação, mas a rede de entrada deve respeitar os pinos de retorno/entrada associados definidos pela TI.

Não desenhar um único retorno comum diretamente nos oito pinos AINnGND sem revisar a configuração recomendada e a topologia de condicionamento no datasheet.

A entrada AUX_IN/AUX_GND é auxiliar e não deve ser contada como um dos oito canais principais.

Pinos críticos:
- 1 SDI; 2 RST/PD; 3 DAISY; 4 REFSEL; 5 REFIO; 6 REFGND; 7 REFCAP.
- 8, 28, 29, 31, 32 AGND; 9 e 30 AVDD.
- 33 DGND; 34 DVDD; 35 DNC; 36 SDO; 37 SCLK; 38 CS.

Pino 35 DNC permanece sem conexão. REFSEL baixo habilita a referência interna. AVDD e DVDD não devem ser confundidos.

Antes do esquemático final, reproduzir os circuitos de alimentação, referência, entrada e desacoplamento do datasheet TI, adaptando apenas após análise do front-end de 0–28 V.
