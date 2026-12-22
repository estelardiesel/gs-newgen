# PILOT-ADC8 — procedimento de caracterização de uma entrada GS

## Instrumentos
- Fonte de bancada isolada/limitada em corrente.
- Multímetro de alta impedância e precisão adequada.
- Osciloscópio com sonda apropriada para verificar transientes.
- Resistores de carga de precisão para ensaios controlados, selecionados após análise.
- Placa piloto ainda sem conexão a uma GS real.

## Fase A — caracterizar a fonte GS
Com documentação e procedimento seguro do módulo:
1. Identificar pino e referência corretos.
2. Medir tensão em repouso e energizado.
3. Observar transientes de alimentação/ligação.
4. Caracterizar impedância de saída apenas por método de carga controlada aprovado; não aplicar carga arbitrária.
5. Registrar tensão mínima, típica e máxima e corrente permitida.

## Fase B — validar front-end com fonte de bancada
1. Manter GS desconectada.
2. Injetar pontos de 0, 1, 3, 5, 12, 24 e 28 V dentro dos limites projetados.
3. Comparar leitura do ADC com multímetro de referência.
4. Medir erro absoluto, erro relativo, offset, ganho, ruído e settling.
5. Verificar corrente drenada pela entrada e aquecimento.
6. Repetir nos oito canais.

## Fase C — teste de sistema
Só após aprovação elétrica:
1. Verificar continuidade e pinagem do chicote.
2. Medir diferença de potencial entre GND da placa e GS_GND_REF.
3. Conectar retorno com GS desenergizada.
4. Confirmar ausência de caminhos de corrente inesperados.
5. Conectar sinais e executar teste controlado com limitação de corrente e proteção validadas.

## Critério de aprovação
Não conectar a GS se a entrada exceder os limites absolutos, se houver fuga/corrente excessiva, erro fora da meta, oscilação, aquecimento, retorno de terra instável ou proteção não caracterizada.
