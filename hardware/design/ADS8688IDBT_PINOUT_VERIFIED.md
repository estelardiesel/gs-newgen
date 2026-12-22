# ADS8688IDBT — mapa de pinos conferido no datasheet TI

**Componente:** ADS8688IDBT  
**Pacote:** TSSOP-38 / DBT  
**Orientação:** vista superior; pino 1 no canto superior esquerdo. Pinos 1–19 descem no lado esquerdo; pinos 20–38 sobem no lado direito conforme desenho do fabricante.

| Pino | Sinal | Função |
|---:|---|---|
| 1 | SDI | Entrada serial |
| 2 | RST/PD | Reset/power-down, ativo baixo |
| 3 | DAISY | Controle de daisy-chain |
| 4 | REFSEL | Seleção da referência, ativo baixo habilita referência interna |
| 5 | REFIO | Referência interna/entrada de referência externa |
| 6 | REFGND | Terra da referência |
| 7 | REFCAP | Capacitor de referência |
| 8 | AGND | Terra analógico |
| 9 | AVDD | Alimentação analógica |
| 10 | AUX_IN | Entrada auxiliar |
| 11 | AUX_GND | Retorno da entrada auxiliar |
| 12 | AIN_6P | Entrada positiva canal 6 |
| 13 | AIN_6GND | Referência/retorno canal 6 |
| 14 | AIN_7P | Entrada positiva canal 7 |
| 15 | AIN_7GND | Referência/retorno canal 7 |
| 16 | AIN_0P | Entrada positiva canal 0 |
| 17 | AIN_0GND | Referência/retorno canal 0 |
| 18 | AIN_1P | Entrada positiva canal 1 |
| 19 | AIN_1GND | Referência/retorno canal 1 |
| 20 | AIN_2GND | Referência/retorno canal 2 |
| 21 | AIN_2P | Entrada positiva canal 2 |
| 22 | AIN_3GND | Referência/retorno canal 3 |
| 23 | AIN_3P | Entrada positiva canal 3 |
| 24 | AIN_4GND | Referência/retorno canal 4 |
| 25 | AIN_4P | Entrada positiva canal 4 |
| 26 | AIN_5GND | Referência/retorno canal 5 |
| 27 | AIN_5P | Entrada positiva canal 5 |
| 28 | AGND | Terra analógico |
| 29 | AGND | Terra analógico |
| 30 | AVDD | Alimentação analógica |
| 31 | AGND | Terra analógico |
| 32 | AGND | Terra analógico |
| 33 | DGND | Terra digital |
| 34 | DVDD | Alimentação digital |
| 35 | DNC | Não conectar |
| 36 | SDO | Saída serial |
| 37 | SCLK | Clock serial |
| 38 | CS | Chip select, ativo baixo |

## Observações obrigatórias de esquemático
- Os oito canais são multiplexados e amostrados sequencialmente.
- Cada entrada analógica possui pino AINnP e respectivo AINnGND. A conexão/condicionamento destes pares deve seguir a configuração de entrada recomendada pela TI; não unir automaticamente todos os AINnGND ao GND digital.
- AUX_IN/AUX_GND não são um nono canal principal; deixar conforme recomendação de datasheet se não utilizado.
- DNC (pino 35) deve permanecer sem conexão.
- REFSEL baixo habilita a referência interna; confirmar a rede de REFIO/REFCAP/REFGND e os capacitores exatamente conforme datasheet.
- AVDD e DVDD são trilhos distintos; dimensionar e desacoplar conforme datasheet. A interface digital pode operar em 3,3 V, mas o nome do pino é DVDD.
- Nunca deixar entradas analógicas flutuando; terminar canais não usados conforme recomendação do fabricante.
- Confirmar pin 1, orientação e land pattern do desenho mecânico DBT antes de associar o footprint KiCad.

## Fonte primária
Texas Instruments, ADS868x datasheet SBAS582C, Rev. C, seção 6 “Pin Configuration and Functions”, DBT TSSOP-38.
https://www.ti.com/lit/ds/symlink/ads8688.pdf
