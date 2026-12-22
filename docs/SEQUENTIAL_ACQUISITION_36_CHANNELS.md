# Estratégia de aquisição sequencial — 50 entradas

## Configuração confirmada pelo responsável do projeto
O equipamento deverá considerar exatamente os pontos exibidos na ferramenta de referência:
- 46 posições numeradas: 01 a 46.
- Entrada CH independente.
- Entrada CL independente.
- Entrada A independente.
- Entrada B independente.

Total: **50 entradas físicas independentes**.

A aquisição será automática e sequencial, um canal por vez. Não é necessário medir todos simultaneamente.

## Organização lógica
- Índices de firmware 0–45: pinos numerados 01–46.
- Índice 46: CH.
- Índice 47: CL.
- Índice 48: A.
- Índice 49: B.

A identificação apresentada ao operador deve usar os rótulos acima, não apenas os índices internos.

## Referências de bancada
Os valores registrados no mapeamento GS1, inclusive os pontos CAN confirmados pelo responsável como medidos em bancada, devem ser preservados. Não substituir por valores genéricos. Registrar a condição de ensaio e não converter valor nominal em tolerância min/max sem validação.

## Arquitetura de ADC candidata
- Sete ADCs multiplexados de oito canais (ADS8688 como candidato) dariam 56 entradas, 50 utilizadas e seis reservas.
- A escolha não está fechada: comparar sete ADCs com alternativas de multiplexadores externos/ADC de maior densidade.
- Todos os sinais exigem front-end de proteção e atenuação apropriado à faixa DC de até 28 V.
- O ADC candidato não aceita 28 V diretamente.
- Considerar carga de entrada, impedância, fuga, acomodação, crosstalk, proteção e calibração.

## Sequência
1. Selecionar a próxima entrada.
2. Aguardar acomodação do front-end e ADC.
3. Descartar conversões iniciais se os ensaios indicarem necessidade.
4. Amostrar, calibrar e registrar a qualidade.
5. Avançar até a entrada 50 e reiniciar o ciclo.

## Segurança e diagnóstico
- Alimentação 30/15 e GND precisam de classificação elétrica própria.
- CH e CL serão medidos passivamente em DC; sem comunicação CAN ativa na V1.
- A e B serão mantidos separados.
- Não marcar aprovação/reprovação sem limites min/max validados por canal.
- Proteção de corrente e desligamento seguro não podem depender apenas do firmware.
