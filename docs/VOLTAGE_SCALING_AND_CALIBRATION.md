# Conversão de tensão e calibração — GS-NEWGEN V1

## Requisitos
- 50 canais físicos: pinos 01–46, CH, CL, A e B.
- Faixa funcional de entrada em estudo: 0–28 V DC.
- Exibição: resolução de 0,1 V.
- Varredura de todos os canais: até 2 s.
- Aquisição sequencial e passiva.

## Modelo preliminar de front-end
Divisor de estudo: Rtop 220 kΩ e Rbottom 100 kΩ, com entrada ADS8688 modelada como 1 MΩ.
Rbottom efetivo = 100k || 1M = 90,909k.
Ganho calculado = 90,909/(220+90,909) = 0,2923977.
V_ADC = V_entrada × ganho.
V_entrada = V_ADC / ganho.

Este modelo não está aprovado para PCB: proteção, filtro, tolerâncias, impedância dinâmica, temperatura e efeito da fonte precisam ser incluídos e ensaiados.

## Conversão ADC
Para a configuração unipolar 0–10,24 V, o firmware usa provisoriamente:
V_ADC = código × 10,24 / 65536.
Confirmar formato de código, faixa selecionada, transferência e latência no datasheet antes de implementar driver físico.

## Calibração
Cada canal deve possuir coeficientes independentes:
V_corrigida = (V_entrada_calculada × ganho_calibrado) + offset_calibrado.
Valores iniciais: ganho=1, offset=0.
Calibração de dois pontos por canal (preferível) usando fonte calibrada e multímetro de referência; usar pontos que cubram faixa baixa e alta, sem exceder faixa segura.
Armazenar coeficientes com versão do esquema, versão do firmware e CRC. Não aceitar coeficientes corrompidos.

## Apresentação
Armazenar valor com precisão interna superior à resolução de tela. Arredondar somente na camada de interface para 0,1 V.
Não confundir resolução de exibição com exatidão de ±0,1 V.

## Estados de leitura
- VALID: conversão e faixa válidas.
- OPEN_OR_UNCONNECTED: circuito aberto/sem sinal, somente se diagnóstico de circuito aberto for validado.
- OVER_RANGE: valor excede faixa de medição calibrada.
- ADC_ERROR: falha de comunicação/conversão.
- UNCALIBRATED: coeficientes não cadastrados.
Não inferir que 0 V significa falha ou que uma tensão específica significa defeito sem tabela de referência aprovada por pino.

## Ensaios necessários
1. Confirmar transferência e faixa ADS8688.
2. Calibrar ao menos 0,5; 1; 3,3; 5; 12; 24; 28 V, com referência rastreável.
3. Medir repetibilidade, deriva térmica e erro entre canais.
4. Testar canal aberto, curto e crosstalk com fixture seguro.
5. Validar varredura de 50 canais em até 2 s.
6. Validar integridade dos dados de calibração.
