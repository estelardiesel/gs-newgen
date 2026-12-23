# GS-NEWGEN — avaliação de encapsulamento do buck principal para soldagem manual (U1 Package Decision Rev A)

## 1. Critério obrigatório
A PCB deve ser 100% SMD e montável manualmente. Preferir terminais gull-wing laterais acessíveis e evitar BGA, CSP, WLCSP, LGA, QFN e DFN. PowerPAD exposto inferior é tecnicamente permitido apenas se houver processo de soldagem e inspeção confiável, mas não é a primeira escolha.

## 2. Candidato atual — TI TPS54360B
- 4,5–60 V operacional, 3,5 A contínuos, limite mínimo de pico do indutor 4,5 A.
- Encapsulamento HSOIC-8 DDA com PowerPAD inferior.
- Grande disponibilidade de documentação e referência oficial 5 V/3,5 A.
- Ponto negativo: o pad térmico inferior deve ser soldado à PCB e conectado a GND; soldagem somente com ferro e sem pré-aquecimento não é o método preferido.
Fonte: https://www.ti.com/product/TPS54360B ; https://www.ti.com/lit/ds/symlink/tps54360b.pdf

## 3. Alternativa para avaliação — SG Micro SGM61630A/B
- 4,3–60 V, 3 A contínuos, 140 mΩ high-side MOSFET.
- Frequência ajustável 200 kHz–2,5 MHz.
- Compensação interna, enable de precisão, proteção térmica, sobretensão e curto.
- O fabricante lista versões SOIC-8 padrão e SOIC-8 com exposed pad. A versão SOIC-8 sem exposed pad é potencialmente mais adequada à soldagem manual com ferro e inspeção visual.
- A versão A tem soft-start; a versão B oferece power-good. Escolher a variante conforme sequência de partida e supervisão.
- Riscos: fornecedor e ecossistema menos estabelecidos que TI; verificar rastreabilidade, distribuição autorizada, disponibilidade real, errata, documentação de aplicação, pinout e comportamento térmico da variante exata.
Fontes:
https://www.sg-micro.com/product/SGM61630A
https://www.sg-micro.com/product/SGM61630B
https://www.sg-micro.com/rect/assets/2e4aa3c1-fd17-4b20-ac75-892cfe5f2e56/SGM61630.pdf

## 4. Alternativa não recomendada para esta corrente — LMR51635
TI lista 60 V e 3,5 A em SOT-23-6. Apesar do tamanho e da ausência de PowerPAD inferior, o pacote é muito pequeno para montagem manual repetível e inspeção simples. Não é a primeira escolha para as placas piloto soldadas à mão.
Fonte: https://www.ti.com/product/LMR16030 (alternate listing)

## 5. Matriz de decisão
| Critério | TPS54360B | SGM61630A/B SOIC-8 | LMR51635 SOT-23-6 |
|---|---|---|---|
| VIN máx | 60 V | 60 V | 60 V |
| Corrente contínua | 3,5 A | 3 A | 3,5 A |
| Terminais laterais | Sim | Sim | Sim, muito pequenos |
| PowerPAD inferior | Sim | Há versão sem pad exposto | Não |
| Complexidade de compensação | Externa | Interna | Interna |
| Documentação/ecossistema | Forte TI | Menor | Forte TI |
| Adequação à montagem manual | Média | Potencialmente melhor | Baixa/média |

## 6. Recomendação
Não trocar U1 automaticamente. Construir dois footprints/esquemas candidatos apenas após validar a versão SGM61630 sem pad exposto e confirmar a distribuição legítima. Fazer uma placa de teste com a alternativa que melhor atende ao método de soldagem disponível. A escolha final deve ponderar térmica, EMI, disponibilidade, custo, estabilidade e capacidade de inspeção.

## 7. Ensaios comparativos
- VIN=24, 27 e 30 V; VOUT=5 V.
- Carga 0,5, 1, 2 e 3 A.
- Ripple e transiente em degrau 0,5→2,5 A.
- Eficiência e temperatura após 45 min.
- Partida e desligamento em VIN mínimo/máximo.
- Curto de saída com fonte limitada e proteção de bancada.
- Surto de entrada definido e medido no pino VIN do CI.
- Inspeção de solda após montagem manual e teste de continuidade do pad (se aplicável).

## Estado
TPS54360B permanece referência técnica. SGM61630A/B SOIC-8 sem exposed pad passa a ser alternativa formal para investigação, não seleção final. Nenhum MPN deve ser comprado em volume antes da avaliação de disponibilidade, autenticidade e ensaio comparativo.
