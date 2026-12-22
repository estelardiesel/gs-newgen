# PILOT-ADC8 — referência de terra e conexão single-ended (Rev B)

## Decisão de cabeamento
A placa será conectada diretamente ao chicote da GS por oito sinais e um retorno comum GS_GND_REF. Não será necessário um fio de referência separado para cada canal no chicote piloto.

## Interpretação correta do ADS8688
O ADS8688 é um ADC de entradas single-ended. Segundo a seção 8.3.1 do datasheet TI SBAS582C:
- AIN_nP é a entrada de sinal.
- AIN_nGND é a entrada negativa/retorno do canal e deve ser conectada a GND na aplicação single-ended.
- AIN_nGND admite ±0,1 V em relação ao GND do ADC.
- Em sistemas modulares, a TI recomenda encaminhar fios separados do terra do sensor/condicionador até os pinos AIN_nGND para lidar com diferenças de potencial.
- A TI recomenda que a resistência externa vista em AIN_nP seja equiparada por resistência equivalente no caminho de AIN_nGND para reduzir offset causado pela impedância externa.

## Aplicação à PILOT-ADC8
O chicote terá um retorno comum GS_GND_REF. Na PCB, esse retorno entra por um caminho dedicado ao domínio analógico de referência. Os oito pinos AIN_nGND serão referenciados a esse domínio seguindo o circuito recomendado pela TI e a análise de queda/retorno.

Não criar oito terras flutuantes independentes. Também não ligar AIN_nGND ao DGND por roteamento arbitrário: a referência deve ser o GND analógico/terra comum recomendado no layout TI. A TI recomenda um plano de terra dedicado contínuo e ligações curtas de baixa impedância para todos os pinos de terra.

## Alimentação
Na placa piloto, +5VA e DVDD/+3V3 são fornecidos por fontes de bancada reguladas. O GND dessas fontes e GS_GND_REF formarão uma referência comum de medição no ponto definido no projeto. Antes de ligar GS energizada, confirmar diferença de potencial entre terras e ausência de caminhos de corrente inesperados.

## Condicionamento e matching
Cada canal terá sua própria rede de entrada. A resistência equivalente do caminho AIN_nGND deve ser avaliada em conjunto com a impedância de saída do pino GS e a resistência total da rede AIN_nP. A igualdade não deve ser presumida nem implementada com um valor aleatório; definir após caracterização da saída da GS e análise de erro.

## Limites de segurança
- 0–28 V contínuos é a faixa de sinal solicitada; nunca aplicar 28 V diretamente ao ADC.
- A proteção interna do ADC não substitui divisor/condicionamento e proteção contra transientes automotivos.
- Não usar a tolerância de ±0,1 V em AIN_nGND como margem para erro de aterramento do sistema.
- Se a GS e o instrumento tiverem terras com diferença de potencial significativa, não conectar até revisar proteção/isolação.

## Fonte primária
Texas Instruments, ADS8684/ADS8688 datasheet SBAS582C, seção 8.3.1 “Analog Inputs”, seção 8.3.2 “Analog Input Impedance” e seção 10 “Power-Supply Recommendations”:
https://www.ti.com/lit/ds/symlink/ads8688.pdf
