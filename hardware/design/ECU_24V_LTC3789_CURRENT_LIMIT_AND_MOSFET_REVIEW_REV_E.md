# GS-NEWGEN — LTC3789: validação da corrente de saída e seleção de MOSFETs (Rev E)

## 1. Correção da referência de componente
O MPN LTC3789IGN#PBF é válido e está listado pela Analog Devices em SSOP-28 narrow (GN), faixa de junção garantida de −40°C a +125°C. O LTC3789EGN#PBF também é SSOP-28 e está especificado para −40°C a +125°C, mas a nota 2 do datasheet distingue a garantia de desempenho: versão E garantida de 0°C a 85°C; características fora dessa faixa asseguradas por projeto/caracterização, enquanto versão I é garantida em toda a faixa −40°C a +125°C. Manter IGN como candidato preferencial por robustez de especificação.
Fontes: datasheet LTC3789 Rev C, página 4; ADI product page.
https://www.analog.com/media/en/technical-documentation/data-sheets/3789fc.pdf
https://www.analog.com/en/products/ltc3789.html

## 2. Corrente de saída — cálculo corrigido e tolerâncias
O LTC3789 oferece três limiares de corrente média via pino ILIM:
- ILIM = SGND: nominal 50mV; faixa datasheet 48mV a 52,5mV.
- ILIM flutuante: nominal 100mV; faixa 90mV a 106mV.
- ILIM = INTVCC: nominal 145mV; faixa 130mV a 160mV.
A função mede a queda em RSENSE2 com IOSENSE+ e IOSENSE− e limita a corrente média através do loop ITH. Não é um desligamento latched nem um eFuse. A proteção de curto-circuito do controlador e a resposta do loop precisam ser verificadas separadamente.
Para ILIM=SGND e RSENSE2=0,100Ω ±1%:
- limite mínimo estimado = 48mV / 0,101Ω = 0,475A;
- nominal = 50mV / 0,100Ω = 0,500A;
- limite máximo estimado = 52,5mV / 0,099Ω = 0,530A.
Logo, não declarar “limite exato de 500mA”; documentar envelope aproximado de 475–530mA, sem incluir erros de layout/temperatura adicionais.
Dissipação no shunt nominal a 0,5A: 0,025W. Escolher shunt low-inductance 2512, 1%, potência nominal adequada e Kelvin routing.

## 3. Filtro IOSENSE — correção do balanceamento
O datasheet recomenda RF=100Ω em ambas as entradas e CF=1µF a 2,2µF para o filtro passa-baixa, com resposta do loop de corrente semelhante ao loop de tensão e crossover ~fSW/10, ganho caindo 20dB/década.
Contudo, em common-mode acima de aproximadamente 3,2V, a corrente de IOSENSE− é 10µA, enquanto IOSENSE+ é 18,3µA quando ILIM está baixo. A ADI mostra que o erro pode ser compensado em primeira ordem usando resistores RF diferentes: se RF+ =100Ω, RF−≈182Ω. Portanto, para a nossa seleção ILIM=SGND, o ponto inicial corrigido é:
- RF+ =100Ω;
- RF− =182Ω;
- CF=1µF a 2,2µF conforme a topologia exata da Figura 7 do datasheet.
A orientação dos sinais e a posição de RSENSE2 devem seguir a Figura 7; não inverter os pinos IOSENSE+/- nem mover o shunt para o lado errado. O shunt fica entre o capacitor bulk de saída e o capacitor de desacoplamento/carga. As trilhas de sense devem ser Kelvin.
O filtro não define sozinho a compensação completa; validar o loop em simulação e bancada, inclusive com saída em curto e common-mode baixo. Datasheet alerta para comportamento de IOSENSE abaixo de ~3,2V e risco de excursão abaixo de −0,3V durante curto; incluir proteção/limitação no ensaio.

## 4. RSENSE do indutor é independente
O resistor RSENSE entre SENSE+ e SENSE− limita a corrente de pico/vale do indutor para o controle em modo corrente. Não é o mesmo que RSENSE2 do limite de corrente média da saída.
Os limiares típicos do comparador de corrente do indutor são aproximadamente 90mV em buck e 140mV em boost, com limites min/max conforme a tabela elétrica. A expressão de RSENSE deve ser verificada em buck e boost e no ponto de transição. O valor de 0,15Ω permanece apenas um candidato calculado para buck, não um valor aprovado para toda a faixa. O ponto VIN=VOUT=24V exige simulação/medição.
Não confundir o pino ILIM com um ajuste do resistor RSENSE: ILIM seleciona a faixa do loop de corrente média IOSENSE.

## 5. MOSFETs da placa de demonstração ADI — referência, não seleção
A placa oficial DC1757B do LTC3789 usa:
- BSC027N04LS-G;
- BSC010NE2LS.
Ambos são Infineon SuperSO8 / PG-TDSON-8, com pad de dreno térmico inferior e footprint de potência. Os valores de RDS(on) são excelentes, mas o pacote SuperSO8/TDSON não atende à meta de montagem manual simples e inspeção visual sem processo térmico especializado. Além disso, o BSC027N04LS-G está marcado como “not for new design” no site Infineon; BSC010NE2LS também está marcado “not for new design”.
Portanto, NÃO copiar estes MPNs para a BOM GS-NEWGEN. Usá-los apenas como referência de desempenho da placa ADI. Procurar equivalentes atuais em SO-8 convencional gull-wing, sem pad inferior exposto/PowerPAK/DFN/QFN/TDSON, com VDS adequado e RDS(on) especificado a VGS próximo de 4,5V. A disponibilidade de MOSFETs convencionais SO-8 com 60–80V e baixa resistência é limitada; pode ser necessário aceitar maior RDS(on), reduzir frequência, usar dois MOSFETs em paralelo por posição ou reavaliar a estratégia de montagem.
Fontes:
https://www.analog.com/media/en/technical-documentation/user-guides/dc1757bf_%282%29.pdf
https://www.infineon.com/part/BSC027N04LS-G
https://www.infineon.com/part/BSC010NE2LS

## 6. Corrente de gate e frequência
O LTC3789 tem resistência de pull-up do driver de gate de 2,6Ω e pull-down de 1,5Ω; tempos típicos de subida/descida de 25ns com carga de teste de 3300pF. A carga de gate dos quatro MOSFETs impacta diretamente o consumo do INTVCC e perdas de comutação. O alvo exploratório Qg ≤20–25nC não é um limite absoluto: calcular Qg total, driver RMS/peak, frequência, perdas de comutação e temperatura.
A frequência nominal interna é 400kHz com VFREQ=1,2V; faixa programável pelo pino FREQ é aproximadamente 200kHz a 640kHz (nominal 400kHz), e PLL permite sincronização 200–600kHz. Definir frequência após comparar tamanho do indutor, MOSFETs e perdas; não escolher 400kHz apenas por conveniência.
O EXTVCC pode alimentar o LDO interno quando acima de 4,8V, mas não exceder 14V. Para esta arquitetura, avaliar se EXTVCC deve permanecer sem uso ou receber uma fonte auxiliar adequada; não ligar ao rail de 24V.

## 7. Proteção de entrada LTC4367
O LTC4367 em MSOP-8 está confirmado em múltiplos graus C/H/I. Usar variante I-grade se a faixa −40°C a +125°C for necessária. O MPN LTC4367IMS8#PBF é listado pela ADI e não é o encapsulamento DFN.
O controlador usa dois MOSFETs N-channel back-to-back. Selecionar MOSFETs não apenas por VDS e RDS(on), mas também por gate leakage, VGS máximo, SOA durante desligamento e capacidade de bloquear corrente reversa. Não há MOSFET selecionado nesta revisão.
A janela UV/OV deve ser calculada com tolerâncias min/max do comparador (500mV ±7,5mV), tolerância dos resistores, ripple da fonte e overshoot. Não congelar 32–34V como valor de corte até fazer o pior caso. LTC4367 desconecta a carga; não limita linearmente nem absorve energia de surto.
Fontes:
https://www.analog.com/media/en/technical-documentation/data-sheets/ltc4367.pdf
https://www.analog.com/en/products/ltc4367.html

## 8. Decisão e gates
- U_ECU: LTC3789IGN#PBF, SSOP-28, candidato preferencial.
- U_IN_OV: LTC4367IMS8#PBF, MSOP-8, candidato preferencial.
- RSENSE2: 0,100Ω ±1%, alvo 475–530mA estimado, provisório.
- RF+: 100Ω; RF−: 182Ω; CF: 1–2,2µF, provisório.
- L_ECU=100µH e RSENSE=0,15Ω permanecem provisórios e requerem revisão de ripple e corrente em transição.
- Q1–Q4 e Q_IN1–Q_IN2 não têm MPN aprovado. MOSFETs da demo board ADI são TDSON/SuperSO8 e não devem ser usados na nossa placa manual.
- Antes da PCB: fechar MOSFETs, cálculo de perdas, frequência, shunt indutor, janela UV/OV, corrente limite e compensação; rodar simulação LTspice, ERC e ensaios com carga eletrônica.
- Sem conexão da ECU real antes de validar saída e proteção em bancada.

## 9. Regra permanente de fabricação
PCB 100% SMD. Não usar BGA, CSP, WLCSP, LGA, QFN, DFN, TDSON/SuperSO8 ou PowerPAK na primeira placa manual. Priorizar SO-8 convencional, MSOP, SSOP, SOT-23 somente quando a dissipação permitir; passivos 0805, shunts 2512, capacitores de potência em encapsulamento SMD maior e terminais visíveis.
