# Proteção de corrente da saída ECU — requisito V1

## Decisão do responsável
- Ajuste interno predefinido de fábrica.
- Sem potenciômetro ou ajuste acessível ao operador.
- Limitação e desligamento devem funcionar em hardware, independentemente do ESP32.
- ESP32 pode monitorar corrente, exibir estado e registrar falhas, mas não é a única barreira de proteção.

## Dados conhecidos
- Alimentação da ECU: 24 V regulados.
- Corrente observada em bancada: aproximadamente 140 mA nas condições de teste informadas.
- 140 mA não representa corrente máxima universal nem inclui necessariamente inrush, variação entre módulos, temperatura ou curto-circuito.

## Arquitetura funcional proposta
24 V regulados -> elemento de proteção de corrente (eFuse/load switch ou controlador de hot-swap apropriado) -> sensor de corrente -> saída ECU/chicote.
A escolha e a ordem finais dependem do componente selecionado e do circuito de monitoramento. O circuito deve:
- Limitar corrente com valor fixo por componentes ou configuração protegida.
- Desligar ou entrar em modo seguro em curto persistente/condição térmica, conforme datasheet.
- Ter estado OFF durante reset/boot e falha de firmware.
- Permitir leitura de corrente pelo ESP32 sem depender dela para o corte.
- Evitar religamento repetitivo automático que possa submeter a ECU a ciclos indesejados.
- Ter indicador de falha e procedimento de rearme deliberado.

## Definição do limite
Não fixar ainda o valor de corrente. Primeiro medir:
1. Corrente estável de diferentes módulos GS em 24 V.
2. Pico de partida/inrush e sua duração.
3. Corrente em estados operacionais distintos.
4. Corrente sob falhas controladas usando carga eletrônica, nunca provocando curto na ECU real.
5. Temperatura do elemento de proteção e queda de tensão.

Depois definir um limite que tolere a maior corrente normal medida, com margem de engenharia justificada, mas proteja chicote, conectores e módulo em falha. Validar tolerâncias do limitador e temperatura.

## Critérios de validação
- Corrente real de disparo medida em várias unidades/temperaturas.
- Tempo de resposta e energia de falha verificados.
- Queda de tensão na saída dentro do orçamento.
- Estado OFF garantido ao ligar, resetar ou perder firmware.
- Testes de curto realizados com fonte/carga de teste, sem ECU conectada.
- Teste final em ECU apenas após aprovação dos ensaios anteriores.

## Não fazer
- Não definir limite igual a 140 mA sem caracterização.
- Não usar potenciômetro acessível ao operador.
- Não confiar apenas em firmware, ADC ou botão STOP.
- Não usar um fusível lento como único limitador de corrente preciso.
