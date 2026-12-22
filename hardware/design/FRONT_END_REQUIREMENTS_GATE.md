# Gate de requisitos antes de fechar front-end 0–28 V

O projeto não deve atribuir valores de componentes por tentativa. Precisamos destes limites de sistema:

| Parâmetro | Estado | Por que importa |
|---|---|---|
| Tensão nominal de medição | 0–28 V DC | Dado do projeto |
| Máximo contínuo real | A confirmar | Define divisor e proteção |
| Transiente positivo/negativo | A caracterizar | Define proteção de surto |
| Impedância de saída de cada pino GS | A medir/confirmar | Evita carregar o circuito medido |
| Corrente máxima que pode ser drenada | A definir | Segurança e não interferência |
| Menor tensão de interesse | A confirmar (muitas abaixo de 5 V) | Define erro relativo/offset |
| Exatidão total requerida | A definir | 0,1 V de resolução não é exatidão |
| Tempo de assentamento permitido | A medir | Necessário para 50 canais em 2 s |
| Temperatura de operação | A definir | Deriva de resistores, referência e proteção |

## Plano de caracterização
Medir com multímetro de alta impedância e instrumento adequado:
- tensão em repouso e durante alimentação da GS;
- impedância de saída, quando tecnicamente possível sem alterar o circuito;
- comportamento ao conectar/desconectar;
- existência de tensões negativas ou pulsos transitórios;
- menor e maior tensão de cada canal conhecido.

Não conectar os pinos diretamente ao protótipo ADC até validar o front-end e proteção.
