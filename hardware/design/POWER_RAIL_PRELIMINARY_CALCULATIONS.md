# GS-NEWGEN — cálculo preliminar dos trilhos de alimentação (Power Rev C)

## Dados documentados dos fabricantes

### ADS8688
A página oficial da TI informa consumo típico de 65 mW por ADS8688 e alimentação analógica de 4,75–5,25 V. DVDD aceita 1,65–5,25 V.
Para sete ADCs:
- Potência típica agregada: 7 × 65 mW = 455 mW.
- Corrente equivalente a 5,0 V, se toda a potência fosse referida a esse trilho: 455 mW / 5 V = 91 mA.
- Esse número é uma estimativa de orçamento, não a corrente de projeto final do trilho; AVDD e DVDD são fontes separadas e a distribuição real deve ser obtida das características elétricas completas e do circuito.

Fonte: https://www.ti.com/product/ADS8688

### ESP32
A Espressif recomenda fonte de 3,3 V com capacidade de pelo menos 500 mA para o ESP32. A corrente de transmissão Wi-Fi pode atingir valores típicos próximos de 240 mA em determinadas condições de teste.
Fonte: https://documentation.espressif.com/ESP32_datasheet_en.pdf

## Orçamento preliminar — sem TFT
- +5VA_ADC: sete ADS8688, potência típica total de 455 mW. Não fechar corrente nominal até separar AVDD/DVDD e acrescentar margem/REF.
- +3V3_DIG: reservar pelo menos 500 mA de capacidade de fonte para o ESP32 conforme recomendação Espressif; outros circuitos digitais devem ser somados.
- TFT 3,5": ainda sem carga calculada; módulo exato e backlight precisam ser definidos.
- Conversor primário 24–30 V: não selecionar até somar trilhos, perdas, corrente de partida, temperatura e margem.

## Orientação preliminar de projeto
1. Projetar o ramo 3V3_DIG com regulador de 3,3 V e capacidade mínima de 500 mA para o ESP32; capacidade adicional será necessária se TFT ou outros periféricos compartilharem esse ramo.
2. Criar um ramo 5VA_ADC dedicado e de baixo ruído, com margem e filtragem; não alimentar display/backlight por esse ramo.
3. Seguir exatamente o desacoplamento TI por ADS8688: 1 µF X7R próximo de AVDD; 10 µF próximo de DVDD; rede REFCAP com 1 µF + 22 µF e REFIO com 10 µF quando a referência interna estiver habilitada, conforme datasheet e layout recomendado.
4. A TI recomenda plano GND dedicado contínuo, caminhos curtos de baixa impedância e separação física de roteamento analógico e digital. Não criar fendas arbitrárias no plano.
5. Definir a alimentação TFT a partir do datasheet do módulo de 3,5 polegadas escolhido, incluindo tensão e corrente do backlight.
6. Calcular potência de entrada no pior caso a 24 V (maior corrente de entrada) e verificar dissipação a 30 V.

## Encapsulamentos e montagem
Todos os componentes da PCB SMD e adequados a soldagem manual. BGA/CSP/WLCSP/LGA/QFN/DFN proibidos. Preferir SOIC/TSSOP/SOT-23/SOT-223/DPAK/TO-252 e passivos 0805; verificar footprints e dissipação.

## Nota de ciclo de vida do ESP32-WROOM-32
A página/datasheet atual da Espressif marca ESP32-WROOM-32 como NRND (Not Recommended for New Designs). Manter como arquitetura compatível, mas antes da compra da PCB piloto comparar a variante ESP32-WROOM-32E ou módulo sucessor com disponibilidade ativa e footprint compatível. Não alterar o projeto sem aprovação.

## Estado
Estimativa documentada dos sete ADS8688 e requisito mínimo de fonte para ESP32 registrados. Não há ainda seleção de buck, reguladores, indutor, TVS, fusível ou capacitores de entrada. Corrente da TFT permanece pendente.
