# Revisão do ADC candidato — ADS8688

## Dados confirmados na documentação TI
- 16 bits, até 500 kSPS agregados.
- 8 canais de entrada multiplexados.
- SPI e suporte a daisy-chain.
- Faixas unipolares: 0–5,12 V e 0–10,24 V.
- Impedância resistiva de entrada: 1 MΩ.
- Proteção de entrada especificada até ±20 V.
- Alimentação analógica de 5 V; I/O digital compatível com faixa de alimentação digital especificada pelo fabricante.

## Consequências para o GS-NEWGEN
1. O sinal de 28 V exige front-end externo de atenuação e proteção.
2. A proteção interna ±20 V não cobre a faixa funcional de 28 V e não substitui proteção externa.
3. O divisor não pode ser calculado como carga infinita: a entrada de 1 MΩ altera a relação.
4. Cinco dispositivos fornecem 40 entradas de conversão, com quatro posições de reserva, mas isso não fecha a arquitetura por si só.
5. Avaliar se ADCs podem ser substituídos por multiplexação externa e ADCs de mais canais após análise de custo, crosstalk, taxa e precisão.
6. Não comprar os componentes até concluir orçamento de erro e ensaios de front-end.

Fonte primária: Texas Instruments, ADS868x datasheet SBAS582C:
https://www.ti.com/lit/ds/symlink/ads8688.pdf
