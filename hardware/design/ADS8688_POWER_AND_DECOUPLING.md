# Alimentação e desacoplamento dos ADS8688 — estimativa V1

## Dados do fabricante
O ADS8688 opera com AVDD entre 4,75 e 5,25 V (nominal 5 V) e DVDD em faixa ampla; para desempenho especificado, observar as condições elétricas do datasheet. O produto indica consumo típico de 65 mW por dispositivo e entrada analógica com impedância resistiva de 1 MΩ.
Fonte: https://www.ti.com/product/ADS8688
Datasheet: https://www.ti.com/lit/ds/symlink/ads8688.pdf

## Estimativa para sete dispositivos
- Potência típica total indicada: 7 × 65 mW = 455 mW.
- Corrente equivalente aproximada no trilho de 5 V: 455 mW / 5 V = 91 mA.
- Este valor é uma estimativa típica de consumo dos ADCs, não a corrente de projeto do regulador.
- O regulador de 5 V também pode alimentar outros circuitos? Preferencialmente manter TFT/backlight fora do trilho analógico e contabilizar cargas separadamente.
- Dimensionar margem usando máximos elétricos do datasheet, condições de operação, referência, tolerâncias e temperatura.

## Desacoplamento
O datasheet recomenda desacoplamento local:
- AVDD: pelo menos 10 µF e 1 µF para AGND em cada alimentação, com 1 µF muito próximo aos pinos.
- DVDD: pelo menos 10 µF próximo ao pino DVDD.
Confirmar a implementação com o esquema de referência e pinagem do encapsulamento exato. Capacitores locais não substituem bulk capacitance do trilho.

## Topologia recomendada
- Conversor principal de 5 V dedicado para os ADCs.
- Distribuição em estrela ou barramento cuidadosamente dimensionado, com desacoplamento local em cada CI.
- Considerar filtro/ferrite por grupo somente após analisar estabilidade do regulador e corrente transitória.
- DVDD pode usar 3,3 V para interface ESP32, se a faixa e condições do datasheet forem atendidas.
- Não alimentar AVDD dos sete ADCs pelo regulador 3V3 do DevKit.
- Manter trilhas SPI digitais afastadas dos nós de alta impedância do front-end.

## Limitações
O ADS8688 mede até ±10,24 V (faixas selecionáveis); sinais externos de até 28 V precisam de atenuação e proteção externa. A proteção integrada de entrada até ±20 V não cobre 28 V e não substitui a rede de proteção.
A impedância de entrada de 1 MΩ deve ser incluída no cálculo do divisor/condicionador; o divisor simples anterior não está aprovado para fabricação.

## Próximos cálculos
1. Somar correntes máximas de AVDD e DVDD para sete CIs.
2. Calcular queda e ripple na distribuição.
3. Definir regulador 5 V com margem térmica e corrente.
4. Simular o front-end completo incluindo 1 MΩ de entrada do ADS8688, proteção e filtro.
5. Medir ruído e erro por canal no protótipo de oito entradas.
