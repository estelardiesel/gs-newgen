# Canal analógico V1 — entrada DC 0–28 V

## Objetivo
Definir um canal de medição passiva para cada uma das 50 entradas físicas. O circuito deve medir DC até 28 V sem aplicar tensão ao pino da ECU e sem compartilhar o nó de sinal com outros canais.

## Topologia funcional candidata
Conector individual -> proteção contra ligação/transientes dimensionada -> resistor série de segurança -> divisor resistivo -> filtro RC -> entrada de ADC multiplexado.

A topologia abaixo é apenas um ponto de partida de engenharia. Não é esquema liberado para montagem nem conexão a uma ECU.

## Exemplo de divisor para avaliação
- Rtop = 220 kΩ (do sinal ao nó ADC)
- Rbottom = 100 kΩ (nó ADC ao GND de medição)
- Modelo de carga da entrada ADC = 1 MΩ para GND
- Faixa ADC selecionada para estudo = 0–10,24 V
- Faixa de entrada externa pretendida = 0–28 V DC

A carga de 1 MΩ fica em paralelo com Rbottom:
Rbottom_eff = 100 kΩ || 1 MΩ = 90,909 kΩ.

Ganho efetivo aproximado:
G = 90,909 / (220 + 90,909) = 0,2924.

Estimativas DC:
- Vin 1,0 V -> Vadc 0,292 V
- Vin 5,0 V -> Vadc 1,462 V
- Vin 6,0 V -> Vadc 1,754 V
- Vin 18,1 V -> Vadc 5,291 V
- Vin 28,0 V -> Vadc 8,187 V

Essas contas são ideais e consideram somente a carga resistiva de 1 MΩ. Não incluem tolerância, corrente de bias/fuga, proteção, filtro, capacitâncias, erro do ADC, temperatura ou aterramento.

## Dissipação aproximada no ponto de 28 V
Corrente pelo divisor carregado: 28 V / 310,909 kΩ ≈ 90,1 µA.
Potência em Rtop: I² × 220 kΩ ≈ 1,79 mW.
Potência em Rbottom: (Vadc² / 100 kΩ) ≈ 0,67 mW.
Selecionar resistores com tensão de trabalho, tolerância, coeficiente térmico e margem de potência adequados; tensão máxima de cada resistor deve ser verificada no datasheet do componente escolhido.

## Pontos críticos antes de fechar o esquema
1. Confirmar a impedância real de entrada do ADC escolhido na faixa e modo de operação.
2. Definir se a proteção é feita antes do divisor, depois do divisor ou em ambos os nós; TVS não deve conduzir durante a faixa normal.
3. Calcular corrente de falha e energia de transientes possíveis.
4. Avaliar se o circuito de medição pode carregar o sinal da ECU. A impedância vista pelo pino é alta, mas precisa ser validada no circuito real.
5. Escolher filtro RC e tempo de acomodação em função da varredura sequencial.
6. Verificar se GND de medição pode compartilhar referência com GND da ECU e com alimentação do ESP32 sem criar caminhos indesejados.
7. Validar o canal com fonte de bancada e multímetro de referência antes de conectar módulo GS.

## Não fazer
- Não ligar 28 V diretamente ao ESP32 ou ao ADC.
- Não considerar a proteção interna do ADC como proteção automotiva.
- Não usar este exemplo como circuito de produção.
- Não ligar a ECU real antes de revisar esquema, layout, proteção e procedimento de teste.

## Próxima revisão
Simular tolerâncias e resposta transitória; escolher proteção e filtro; depois desenhar o esquemático KiCad de um canal e replicar em 50 entradas.
