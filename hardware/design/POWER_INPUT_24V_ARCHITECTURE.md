# GS-NEWGEN — arquitetura da alimentação principal 24 V (Power Rev A)

## Requisitos confirmados
- Entrada pelo jack DC: tensão mínima definida pelo projeto = 24 V DC.
- O instrumento possui alimentação própria; não utiliza a alimentação da GS para alimentar seus circuitos.
- A GS fornece os sinais de medição e o GS_GND_REF do chicote.
- O GND de medição pode precisar de referência comum ao domínio analógico; portanto, a alimentação independente não significa isolamento galvânico.
- TFT 3,5" sem touch.
- ESP32-WROOM-32.
- Sete ADS8688 para a arquitetura final de 50 canais.
- PCB 100% SMD, sem BGA/CSP/WLCSP/LGA/QFN/DFN, preparada para soldagem manual.

## Arquitetura funcional proposta
J_PWR (24V_IN)
 -> proteção de polaridade reversa
 -> fusível ou proteção eletrônica de sobrecorrente
 -> proteção contra surtos/transientes dimensionada para a fonte e ambiente
 -> filtro EMI de entrada
 -> conversor buck principal
 -> barramento intermediário regulado
 -> conversores/reguladores locais:
    +5VA_ADC (alimentação analógica ADS8688, conforme datasheet)
    +3V3_DIG (ESP32, lógica e I/O ADC quando compatível)
    trilho TFT (conforme módulo TFT específico)
    trilhos auxiliares se exigidos por periféricos.

## Estratégia recomendada
- Usar um buck primário de ampla faixa de entrada, com margem real acima da tensão máxima esperada na entrada; 24 V é o mínimo de operação, não o máximo.
- Não selecionar o conversor apenas por "24 V nominal". Definir V_IN_MAX, surtos, polaridade, potência, eficiência e dissipação.
- Separar fisicamente o estágio de potência do front-end analógico e dos ADS8688.
- Usar reguladores locais de baixo ruído para trilhos analógicos quando necessário, alimentados a partir do barramento intermediário.
- Dimensionar o trilho 3V3 para pico de corrente do ESP32 durante transmissão Wi-Fi/Bluetooth, se essas funções forem usadas.
- Dimensionar TFT pela especificação do módulo real, incluindo backlight; não assumir que todo display TFT 3,5" usa a mesma tensão/corrente.
- Prever sequência de partida, reset supervisor e sinal POWER_GOOD para manter ESP32/ADC em estado definido durante rampas.
- Incluir medição de tensão da entrada e dos trilhos para diagnóstico de falhas.

## Retornos e aterramento
- Separar caminho de corrente pulsante do buck e backlight do caminho de referência analógica.
- Manter plano de GND contínuo quando recomendado pelo fabricante dos ADCs; controlar o posicionamento e o retorno de correntes.
- GS_GND_REF entra por conector dedicado e se conecta ao domínio de referência analógica em ponto controlado.
- Não conduzir corrente de ESP32, TFT, backlight ou conversores pelo fio GS_GND_REF.
- Não declarar isolamento galvânico: se o usuário desejar isolamento entre instrumento e GS, será necessário estágio isolado de sinais/alimentação, com custo e complexidade adicionais.

## Dimensionamento — dados ainda necessários
1. V_IN_MAX real da fonte/adaptador e faixa de transientes.
2. Potência/corrente máxima do módulo TFT específico.
3. Corrente de pico e periféricos do ESP32.
4. Correntes reais dos trilhos analógicos/digitais para sete ADS8688.
5. Eficiência e elevação térmica admissíveis no gabinete.
6. Uso ou não de Wi-Fi/Bluetooth durante a varredura.

Não assumir consumo da GS de 90–110 mA como orçamento da fonte do instrumento: é consumo global do módulo GS, não do GS-NEWGEN.

## Política de componentes e montagem
- Todos os componentes da PCB SMD.
- Proibidos BGA, CSP, WLCSP, LGA, QFN e DFN.
- Preferir controladores e MOSFETs em SOIC/TSSOP/SOT-23/SOT-223/DPAK/TO-252 ou TO-263, com terminais expostos e soldáveis.
- Passivos 0805 preferenciais; 0603 apenas quando necessário.
- Componentes de proteção em SMA/SMB/SMC/SOD-123 ou packages equivalentes com terminais acessíveis, conforme energia e dissipação.
- Nenhum footprint/MPN será aprovado sem conferir datasheet e land pattern.

## Ensaios da fonte
1. Inspeção e teste de curto antes de energizar.
2. Alimentar com fonte de bancada limitada em corrente.
3. Testar entrada no mínimo de 24 V e no máximo de projeto definido.
4. Validar todos os trilhos sem placas/cargas sensíveis conectadas.
5. Aplicar carga eletrônica por trilho e verificar regulação, ripple e temperatura.
6. Testar partida, desligamento, brownout e curto protegido.
7. Medir ruído acoplado ao front-end ADC.
8. Só integrar ADC/ESP32/TFT após aprovação do estágio de alimentação.

## Estado
Arquitetura funcional preliminar. Ainda não é esquema elétrico fechado e não contém valores, MPNs ou footprints liberados. A seleção de componentes aguarda tensão máxima da fonte, corrente do display e orçamento de potência completo.
