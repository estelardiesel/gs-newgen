# GS-NEWGEN — orçamento preliminar de cargas (sem estimativas inventadas)

| Trilho | Cargas | Dados para dimensionar |
|---|---|---|
| +5VA_ADC | 7 × ADS8688 e referências/analógico | Corrente por ADC e margem conforme datasheet |
| +3V3_DIG | ESP32-WROOM-32, lógica, decodificador e I/O | Pico de corrente, RF ativo e periféricos |
| TFT | Painel 3,5", controlador e backlight | MPN exato do módulo e corrente de backlight |
| AUX | Memória, buzzer ou interfaces futuras | Definir apenas quando escopo for aprovado |

## Regras
- Não usar o consumo de 90–110 mA da GS como consumo do instrumento.
- Não dimensionar o 3V3 pelo consumo médio do ESP32; considerar picos.
- Não dimensionar a TFT sem datasheet do módulo.
- Reservar margem térmica e de corrente; a margem será definida após medir/obter as cargas reais.
- Somar potência de saída e perdas dos conversores para selecionar o buck primário.
