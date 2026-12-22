# PILOT-ADC8 — conexão direta à GS (interface single-ended referenciada)

## Decisão de interface
A placa piloto será ligada diretamente ao chicote da GS: oito fios de sinal dos pinos testados e um fio de referência GND da própria GS. Não exigir fonte de referência externa por canal.

"Conexão direta" descreve a interface de cabeamento. Os sinais não vão diretamente aos pinos do ADS8688: cada entrada passa por seu front-end individual de proteção, limitação e condicionamento.

## Conector J1 proposto
- J1.1 = GS_SIG_01
- J1.2 = GS_SIG_02
- J1.3 = GS_SIG_03
- J1.4 = GS_SIG_04
- J1.5 = GS_SIG_05
- J1.6 = GS_SIG_06
- J1.7 = GS_SIG_07
- J1.8 = GS_SIG_08
- J1.9 = GS_GND_REF

O pinout mecânico final do conector e o mapeamento de cada sinal para os pinos reais da GS devem ser confirmados com a tabela de pinagem oficial do projeto antes de fabricar o chicote.

## Referência analógica
O ADS8688 é single-ended: cada AIN_nP mede em relação ao respectivo AIN_nGND. Para a aplicação, os AIN_nGND serão referenciados ao GND analógico comum da placa, ligado ao GS_GND_REF pelo caminho dedicado definido no layout. O datasheet permite ±0,1 V no pino AIN_nGND em relação ao GND do ADC, mas isso não deve ser tratado como margem normal de aterramento.

A TI recomenda resistência externa equivalente nos caminhos AIN_nP e AIN_nGND para minimizar offset por impedância de fonte. Portanto, o matching será calculado após caracterizar a impedância dos pinos da GS; não escolher resistores aleatoriamente.

## Separação de alimentação
A alimentação da eletrônica da placa permanece independente da GS na PILOT-ADC8 (fontes reguladas de bancada +5VA e DVDD/+3V3 durante validação). O GND da alimentação da bancada e GS_GND_REF terão referência comum no ponto definido pelo projeto, após verificação de diferença de potencial.

## Proteção e limites
- Não conectar pinos da GS diretamente ao ADS8688.
- O front-end deve limitar a tensão aplicada ao ADC dentro das condições recomendadas pela TI.
- 0–28 V DC é faixa de sinal do projeto, mas não representa imunidade a transientes automotivos.
- Dimensionar resistores, clamp e filtro após conhecer impedância da fonte GS, corrente máxima permitida, transientes e erro admissível.
- Avaliar falhas de ligação: GND ausente, inversão do chicote, curto de sinal a GND e aplicação acidental de alimentação.
- Na fase de bancada, conectar com a GS desenergizada e seguir procedimento de validação.

## Testes de validação
1. Com GS desconectada, verificar continuidade do chicote e ausência de curto entre sinais.
2. Alimentar a placa apenas pelas fontes reguladas de bancada.
3. Verificar diferença de potencial entre GND da bancada e GS_GND_REF antes de interligá-los.
4. Conectar o retorno GS_GND_REF pelo ponto dedicado.
5. Testar um canal com fonte limitada e tensão conhecida.
6. Repetir nos oito canais e comparar com multímetro de referência.
7. Só depois realizar ensaio controlado com módulo GS.

## Estado
A interface do chicote está definida. Topologia final de aterramento, matching de impedância e valores do front-end permanecem pendentes de caracterização dos pinos GS e revisão do layout recomendado pela TI.
