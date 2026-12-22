# Front-end analógico — estudo de um canal 0–28 V para ADS8688

## Objetivo
Projetar um canal de observação passiva DC para a entrada ADS8688, usando a faixa unipolar 0–10,24 V. O circuito deve aceitar a faixa funcional pretendida de 0–28 V DC, sem conectar a ECU até validação completa.

## Dados do ADC confirmados na documentação TI
- ADS8688: 16 bits, 8 canais multiplexados.
- AVDD: 4,75–5,25 V.
- DVDD: 1,65 V até AVDD; para desempenho especificado, consultar faixa de 2,7–5,25 V.
- Impedância resistiva de entrada: 1 MΩ.
- Faixa unipolar programável: 0–10,24 V.
- Proteção interna de entrada até ±20 V, apenas proteção secundária; não substitui proteção externa.
Fontes:
https://www.ti.com/product/ADS8688
https://www.ti.com/lit/ds/symlink/ads8688.pdf
https://www.ti.com/lit/ug/sbau230c/sbau230c.pdf

## Topologia de estudo (não liberada para montagem)
Entrada do conector -> proteção externa a selecionar -> resistor série -> divisor resistivo -> filtro RC -> AINx do ADS8688.
O retorno de medição deve ser definido por canal/banco e compatibilizado com a referência de terra do módulo GS. Não unir terras ou linhas CAN sem revisar o esquema e o chicote.

## Divisor candidato para análise
- Rtop = 220 kΩ (entrada ao nó ADC)
- Rbottom = 100 kΩ (nó ADC ao AIN_GND)
- Impedância ADC modelada como 1 MΩ em paralelo com Rbottom.
- Rbottom efetivo = 100 kΩ || 1 MΩ = 90,909 kΩ.
- Ganho ideal com carga = 90,909/(220+90,909) = 0,2924.
- 28 V de entrada -> aproximadamente 8,19 V no ADC.
- 24 V -> aproximadamente 7,02 V.
- 5 V -> aproximadamente 1,46 V.
- 1 V -> aproximadamente 0,292 V.
Todos os valores são cálculos ideais; não incluem tolerâncias, fuga, proteção, filtro, temperatura, erros ADC ou resistência do chicote.

A entrada máxima funcional de 28 V fica abaixo do limite 10,24 V do range selecionado, mas a margem de 2,05 V precisa acomodar tolerâncias e transientes normais. Não usar a proteção interna ±20 V como justificativa para aceitar surtos.

## Questão crítica de carga no pino da ECU
A impedância total aproximada vista pela fonte, neste modelo simplificado, é Rtop + (Rbottom || 1 MΩ) ≈ 311 kΩ. Isso é uma carga relativamente alta, mas a adequação deve ser confirmada com a ECU e com a referência de medição. Se o divisor for modificado, recalcular toda a escala e erro.

## Proteção externa
A escolha de TVS, resistor série, fusível/elemento limitador e clamps depende da energia e polaridade dos transientes que podem aparecer no chicote. Não escolher TVS apenas pela tensão nominal: verificar VRWM, tensão de clamp na corrente prevista, potência de pulso, capacitância, corrente de fuga e coordenação com resistor série.
A EVM ADS8688 da TI mostra TVS como opção DNP (não populada) e filtro RC no ADC; isso é referência de arquitetura, não validação para chicote automotivo.
Não copiar a TVS da EVM como proteção de 28 V sem análise.

## Filtro
O filtro deve limitar ruído sem impedir acomodação da leitura dentro do orçamento de 2 s/50 canais. Definir R/C depois de modelar a impedância de entrada e a proteção. Usar capacitor de baixa absorção dielétrica/boa estabilidade, preferencialmente C0G/NP0 quando valores e tamanho forem viáveis.
Não definir frequência de corte sem considerar tempo de settling e varredura.

## Calibração e firmware
- ADC range: configurar cada canal para 0–10,24 V.
- Converter código bruto em tensão ADC usando a transferência oficial e referência configurada.
- Converter tensão ADC em tensão do conector usando ganho efetivo medido/calculado.
- Fazer calibração de ganho e offset por canal ou por lote; armazenar coeficientes com versão.
- Exibir uma casa decimal (0,1 V), mas armazenar valor interno com maior precisão.
- Não classificar canal como OK/FAIL até haver limites oficiais de referência para cada pino.
- Estado inicial: "referência não cadastrada" em vez de inventar faixa normal.

## Plano de validação em bancada
1. Testar um único canal sem ECU com fonte limitada: 0; 0,5; 1; 2; 3,3; 5; 6; 12; 18; 24; 28 V.
2. Comparar com multímetro de referência.
3. Medir erro, repetibilidade, offset e ganho.
4. Testar subida/descida e temperatura.
5. Testar canal aberto, curto à referência e transientes controlados apenas em fixture apropriado.
6. Medir influência do canal no sinal da fonte/ECU usando fonte de impedância conhecida.
7. Medir crosstalk e tempo de acomodação após troca de canal.
8. Só após aprovação, replicar o front-end em oito canais.

## Estado
Estudo inicial de divisor concluído. Proteção externa, filtro, resistor série, footprint, valores finais e PCB ainda pendentes. Não conectar à ECU real até revisão e ensaios aprovados.
