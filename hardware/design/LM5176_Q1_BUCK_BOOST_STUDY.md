# Estudo preliminar do conversor buck-boost 24 V — GS-NEWGEN

## Requisitos
- Entrada do equipamento: 24–30 V DC.
- Saída de alimentação da ECU: 24 V regulados em toda a faixa.
- Carga observada: 140 mA em bancada (3,36 W); não representa corrente máxima garantida.
- Proteção downstream: eFuse com limite interno fixo, valor ainda não definido.

## Controlador candidato
Texas Instruments LM5176-Q1 (preferível avaliar a versão automotiva) ou LM5176.
- Topologia síncrona buck-boost de quatro chaves.
- Faixa de entrada: 4,2–55 V (60 V abs max).
- Saída ajustável: 0,8–55 V.
- Opera com saída abaixo, igual ou acima da entrada.
- Drivers de gate integrados para MOSFETs externos.
- Limite de corrente ciclo a ciclo, soft-start, UVLO, OVP e proteção térmica.
- A versão Q1 é AEC-Q100 qualificada.
Fontes TI:
https://www.ti.com/product/LM5176-Q1
https://www.ti.com/lit/ds/symlink/lm5176-q1.pdf
Versão padrão:
https://www.ti.com/product/LM5176

Este é candidato para estudo, não componente aprovado. O projeto exige cálculo de MOSFETs, indutor, shunt/sense, capacitores, compensação, layout e análise térmica.

## Por que buck-boost
Com entrada de 24 V, um buck não consegue garantir 24 V regulados por causa da margem de dropout. Com entrada de 30 V, um buck pode reduzir. A topologia buck-boost permite manter 24 V na transição e nas duas condições.

## Potência de referência
- 24 V × 0,14 A = 3,36 W observados.
- Adicionar perdas e margem só após medir inrush e diferentes ECUs.
- Não declarar 200 mA como limite final.
- A corrente de entrada depende da eficiência e da potência dos demais trilhos; não estimar a fonte do aparelho apenas pela carga ECU.

## Bloco funcional
Jack 24–30 V -> fusível/proteção de polaridade/transientes -> barramento protegido -> LM5176-Q1 buck-boost -> 24 V -> TPS2662x eFuse (candidato) -> chicote ECU.

O eFuse protege o ramo de saída/chicote e deve ter limite fixo. O LM5176 tem proteções próprias para seu conversor, mas isso não substitui o eFuse downstream.

## Plano de validação
1. Simular o controlador no WEBENCH/PLECS ou modelo SPICE disponível.
2. Calcular operação em VIN=24 V, 27 V e 30 V, carga mínima e máxima.
3. Verificar transição buck/boost, ripple, estabilidade e resposta a degraus.
4. Dimensionar componentes com derating e análise térmica.
5. Construir protótipo de fonte separado, sem ECU.
6. Testar com carga eletrônica, curto controlado e falhas de entrada.
7. Confirmar 24 V de saída em toda faixa antes de integrar eFuse e chicote.

## Decisão
LM5176-Q1 é o primeiro candidato para dimensionamento detalhado. Não congelar BOM, indutor, MOSFETs ou PCB sem cálculo e simulação completos.
