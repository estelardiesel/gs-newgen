# PILOT-ADC8 — topologia correta do GND analógico (Rev C)

## Fonte primária
TI ADS8684/ADS8688 datasheet SBAS582C, seção 8.3.1, página 22:
https://www.ti.com/lit/ds/symlink/ads8688.pdf

## Requisito do fabricante
- O ADS8688 é single-ended.
- AIN_nP é a entrada de sinal.
- AIN_nGND é a entrada negativa e deve ser ligada a GND.
- O conversor mede AIN_nP menos AIN_nGND.
- Cada entrada apresenta impedância resistiva nominal de 1 MΩ.
- A TI recomenda casar a impedância externa vista em AIN_nP com resistência equivalente no caminho AIN_nGND para minimizar erro de offset.
- A TI recomenda fios separados entre AIN_nGND e o terra do sensor/condicionador quando houver diferença de potencial em sistemas modulares.

## Implementação com o chicote escolhido
O chicote piloto terá oito sinais e um único condutor GS_GND_REF. Na PCB:
1. GS_GND_REF chega a um ponto de entrada dedicado de referência analógica.
2. Esse ponto conecta ao plano/ilha de AGND conforme o layout de retorno aprovado.
3. Cada pino AIN_nGND recebe conexão curta e individual a esse domínio de AGND, com roteamento em estrela ou topologia de baixa impedância revisada no layout.
4. Não encadear os pinos AIN_nGND em trilha longa que carregue correntes de outros circuitos.
5. DGND e AGND devem seguir o plano de aterramento recomendado pela TI; não criar cortes arbitrários no plano de terra.

Um único fio GS_GND_REF é a interface externa acordada. Ele não elimina a necessidade de roteamento local adequado na placa. Se testes mostrarem queda/ruído no retorno comum, rever chicote e considerar condutores de retorno adicionais por grupo/canal.

## Alimentação de bancada
Na PILOT-ADC8, +5VA e DVDD/+3V3 são fornecidos por fontes reguladas. O negativo da fonte deve ser referenciado ao GS_GND_REF em ponto controlado. Antes de unir terras, medir a diferença de potencial e garantir que não exista caminho de corrente inesperado. Não conectar uma GS energizada enquanto a topologia de bancada estiver sem validação.

## Proibição
Não interpretar a faixa ±0,1 V permitida em AIN_nGND como margem de projeto para diferenças de terra. Ela é uma condição elétrica especificada, não substitui uma conexão de terra bem projetada.
