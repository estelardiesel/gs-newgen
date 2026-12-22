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

## Topologia de referência
A entrada é tratada como medição single-ended referenciada ao GND da GS. A referência do chicote deve entrar na placa por caminho dedicado e protegido, e conectar ao plano de referência analógica no ponto definido pelo layout. Não passar corrente de retorno de potência pelo caminho de medição.

Cada canal usa uma célula própria. O retorno/referência AINnGND do ADS8688 será conectado conforme circuito recomendado pela TI para operação single-ended; não criar oito terras independentes nem unir arbitrariamente os pinos negativos ao DGND.

## Separação de alimentação
A alimentação da eletrônica da placa permanece independente da GS na PILOT-ADC8 (fontes reguladas de bancada +5VA e +3V3 durante validação). O GND de referência da GS será comum ao domínio analógico de medição conforme estratégia de aterramento revisada. Isso não significa alimentar o ADC a partir da GS.

## Proteção e limites
- Não conectar pinos da GS diretamente ao ADS8688.
- O front-end deve limitar a tensão aplicada ao ADC dentro das condições recomendadas pela TI.
- 0–28 V DC é faixa de sinal do projeto, mas não representa imunidade a transientes automotivos.
- Dimensionar resistores, clamp e filtro após conhecer impedância da fonte GS, corrente máxima permitida, transientes e erro admissível.
- Avaliar falhas de ligação: GND ausente, inversão do chicote, curto de sinal a GND e aplicação acidental de alimentação.
- Recomendar proteção de entrada e sequência de conexão com a GS desenergizada na fase de bancada.

## Testes de validação
1. Com GS desconectada, verificar continuidade do chicote e ausência de curto entre sinais.
2. Alimentar a placa apenas pelas fontes reguladas de bancada.
3. Conectar GND de referência da GS primeiro, com a GS desligada, conforme procedimento de bancada aprovado.
4. Confirmar ausência de diferença de potencial perigosa entre os terras antes de ligar sinais.
5. Testar um canal com fonte limitada e tensão conhecida.
6. Repetir nos oito canais e comparar com multímetro de referência.
7. Só depois realizar ensaio controlado com módulo GS.

## Questão em aberto
A arquitetura de referência está definida; os valores do front-end e o aterramento final não estão liberados até revisar o circuito de entrada TI e medir/confirmar impedância de saída dos pinos GS, corrente de carga permitida e envelope de transientes.
