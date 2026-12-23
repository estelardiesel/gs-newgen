# GS-NEWGEN — inventário lógico de 50 pontos (Rev A)

## Regra de contagem aplicada
A especificação atual é interpretada como:
- 46 pontos principais (MAIN46);
- CAN-H e CAN-L como dois pontos adicionais dedicados;
- dois pontos adicionais independentes AUX_A e AUX_B;
- total: 50 pontos.

## Proveniência e lacunas
Os 34 pontos principais preenchidos e os dois pontos CAN foram transcritos do mapeamento GS1 em GS-PRO-1.0:
https://github.com/estelardiesel/GS-PRO-1.0/blob/main/docs/mapeamento-pinos-externos-gs1.csv

A fonte disponível nesse arquivo contém 36 linhas de pinos externos, incluindo A1/CAN-H e A4/CAN-L. Como CAN-H e CAN-L devem ser pontos extras separados dos 46, foram separados do grupo MAIN46. Assim, apenas 34 dos 46 pontos principais estão atualmente identificados nessa tabela. P35–P46 permanecem explicitamente pendentes; não inventar pinos para preencher a contagem.

AUX_A e AUX_B foram mantidos como canais independentes, sem assumir que correspondem aos conectores externos A/B. Seus pinos físicos precisam ser confirmados na documentação/imagem original do aparelho de teste.

## Importante: classificação elétrica
As tensões na fonte são valores de referência, não limites min/max. O inventário inclui alimentação de 24 V, terras, comandos de solenoides, sinais de sensores e comunicação. Não conectar todos esses pontos diretamente ao front-end de 0–28 V. Cada classe requer avaliação separada:
- alimentação: avaliar presença e sequência, sem carregar linha;
- terra: medir queda/referência com entrada apropriada;
- comandos de solenoide: validar forma de onda, transientes e se o teste pretendido é tensão média, estado estático ou PWM;
- sensores: verificar impedância e limites;
- CAN-H/L: usar front-end dedicado de alta impedância e adequado a sinais diferenciais/barramento; não tratar como dois sinais DC genéricos;
- K-line/tacógrafo: requerem classificação e proteção próprias.

## ADC/channel allocation
Os campos adc_device e adc_channel permanecem TBD. Não alocar canais fisicamente antes de definir:
1. quais 50 pontos realmente precisam de medição analógica;
2. quais serão medidos por front-end dedicado (CAN/K-line/terra/alimentação);
3. faixa, impedância, proteção e retorno de cada classe;
4. topologia do conector e chicote.

## Estado
Matriz lógica criada para reconciliação. Não é pinout de fabricação, chicote, nem aprovação de conexão à ECU. A definição de 46 + CAN-H/L + AUX_A/B deve ser confirmada contra o desenho/foto original do equipamento de referência.
