# Plano de validação — 50 entradas

## Configuração
- 01–46: pinos numerados.
- CH e CL: entradas independentes de observação passiva DC.
- A e B: entradas auxiliares independentes.
- Total: 50 entradas físicas, varredura sequencial.

## Etapa 1 — canal único sem ECU
Usar fonte de bancada isolada/limitada e multímetro de referência. Aplicar pontos: 0; 0,5; 1; 2; 3,3; 5; 6; 12; 18,1; 24; 28 V, dentro das condições seguras do circuito de teste.
Registrar tensão de entrada, tensão ADC, tensão calculada, erro, temperatura, instrumento e data.

## Etapa 2 — repetibilidade
- Repetir cada ponto em subida e descida.
- Fazer múltiplas leituras por ponto.
- Medir ruído e estabilidade.
- Calcular erro absoluto, relativo, offset e ganho.
- Definir tolerâncias somente depois de caracterizar componentes e ADC.

## Etapa 3 — independência entre canais
- Aplicar tensão em um canal e manter os demais em 0 V.
- Confirmar que canais vizinhos não exibem tensão indevida.
- Alternar entradas em diferentes níveis e verificar crosstalk.
- Testar canal aberto e curto à referência com fonte limitada, sem ECU.

## Etapa 4 — varredura de 50 entradas
- Verificar ordem 01–46, CH, CL, A, B.
- Medir tempo de acomodação após troca de canal.
- Verificar se a primeira conversão após troca precisa ser descartada.
- Verificar taxa de atualização da tela e latência.
- Confirmar identificação do canal e timestamp.

## Etapa 5 — integração
Somente após aprovação das etapas anteriores: conectar chicote de teste e módulo GS conhecido, com alimentação protegida e monitoramento de corrente. Nunca usar limites de aprovação sem uma população de medições de módulos bons e condições de teste documentadas.

## Critérios para liberar PCB
- Esquemático revisado.
- Simulação do front-end concluída.
- Proteção e limites de falha documentados.
- Erro de medição dentro da meta acordada.
- Crosstalk e acomodação medidos.
- BOM com part numbers e ratings conferidos.
- Testes sem ECU aprovados.
