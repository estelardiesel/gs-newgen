# Revisão do eFuse TPS2662x para a saída GS

O TPS2662x da Texas Instruments é o candidato principal para a proteção de corrente da saída de 24 V da ECU, pois a faixa de limite ajustável começa em 25 mA e vai até 880 mA. A família opera de 4,5 a 60 V e oferece IMON, soft-start, proteção térmica, curto-circuito e variantes latch-off/auto-retry.

Página oficial: https://www.ti.com/product/TPS2662
Datasheet: https://www.ti.com/lit/ds/symlink/tps2662.pdf

## Comparação
- TPS2663: faixa 0,6–6 A; inadequado para limiar próximo de consumo observado de 140 mA.
- TPS2660: faixa 0,1–2,23 A; possível, mas menos adequado que TPS2662 para faixa baixa.
- TPS2662: faixa 0,025–0,88 A; melhor correspondência preliminar.

## Variante
Avaliar TPS26620/TPS26622/TPS26624 para latch-off. Seleção final depende da proteção de polaridade necessária na saída e dos detalhes do datasheet.

## Cautela metrológica
TI divulga ±5% de precisão no limite de 880 mA. Não extrapolar essa precisão a 140–200 mA. Verificar a curva/tabela de limite em baixa corrente e testar amostras reais.

## Queda de tensão estimada
RON típico = 478 mΩ. Em 140 mA, queda típica calculada ≈67 mV e dissipação ≈9,4 mW. Confirmar máximos e temperatura no datasheet.

Nenhum valor de limite está definido. Medir corrente estável, inrush e variações em várias ECUs, depois validar o disparo com carga eletrônica antes de conectar uma ECU.
