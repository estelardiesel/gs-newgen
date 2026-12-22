# Decisão de arquitetura ADC — GS-NEWGEN V1

## Decisão do responsável
Adotar o Texas Instruments ADS8688 como ADC selecionado para a arquitetura V1. A alternativa de multiplexadores externos + ADS1115 deixa de ser a arquitetura principal; pode permanecer apenas como comparação histórica/alternativa futura.

## Requisitos confirmados
- 50 entradas independentes: pinos 01–46 + CH + CL + A + B.
- Aquisição sequencial automática.
- Ciclo completo de 50 entradas em até 2,0 s.
- Resolução de apresentação na TFT: 0,1 V (uma casa decimal).
- Faixa de medição planejada: 0–28 V DC.
- TFT 3,5" sem touch, com botões físicos.

## Dimensionamento lógico
ADS8688 possui 8 entradas multiplexadas por componente. Sete dispositivos oferecem 56 canais:
- ADC U1: canais 1–8
- ADC U2: canais 9–16
- ADC U3: canais 17–24
- ADC U4: canais 25–32
- ADC U5: canais 33–40
- ADC U6: canais 41–48
- ADC U7: canais 49–56

Mapeamento funcional inicial:
- 01–46: entradas principais.
- CH, CL, A, B: entradas extras (quatro das posições 47–50).
- Seis canais restantes: reserva; não conectar a sinais sem revisão de esquema.
O mapeamento físico final entre conectores, canais ADC e índices firmware será uma tabela versionada, revisada antes do layout.

## Dados técnicos relevantes
Segundo a Texas Instruments, ADS8688 é um SAR de 16 bits, 8 canais multiplexados, até 500 kSPS agregados, interface SPI, faixa unipolar programável até 0–10,24 V e impedância de entrada resistiva de 1 MΩ. A proteção de entrada integrada é especificada até ±20 V. Alimentação analógica 5 V; alimentação digital de 1,65 a 5,25 V.
Fonte: https://www.ti.com/product/ADS8688
Datasheet: https://www.ti.com/lit/ds/symlink/ads8688.pdf

## Limites e condicionamento analógico
- A entrada de 28 V não pode ser conectada diretamente ao ADS8688.
- A proteção integrada de ±20 V não cobre a faixa funcional de 28 V e não é proteção automotiva primária.
- Cada uma das 50 entradas deve ter front-end de atenuação/proteção dimensionado e validado, considerando a impedância de 1 MΩ do ADC, correntes de fuga, transientes, tolerâncias, filtros e carga permitida sobre o pino da ECU.
- Não assumir que um divisor resistivo calculado sem o modelo completo do ADC fornece a relação esperada.
- Linhas 30/15, GND, CH/CL e A/B devem ter classificação elétrica e referência de medição documentadas; não tratar alimentação/terra como sinal comum.
- CH/CL serão observados passivamente em DC na V1; não haverá transmissão nem transceptor CAN ativo.

## Orçamento de tempo
Meta: 2,0 s / 50 canais = 40 ms médios por canal, incluindo seleção, acomodação, conversão, processamento e armazenamento.
O throughput nominal do ADS8688 é muito superior ao mínimo necessário; o gargalo provável será o front-end (filtros/acomodação), comunicação SPI entre sete ADCs, firmware e atualização do display. Validar medindo o tempo real de varredura completa.

## Resolução visual versus exatidão
A apresentação de 0,1 V significa arredondar a leitura exibida para uma casa decimal. Isso não significa exatidão garantida de ±0,1 V. Definir exatidão após protótipo, calibração e ensaios em pontos conhecidos por canal.

## Próximos passos
1. Fechar arquitetura de alimentação analógica 5 V, digital 3,3 V e referência/desacoplamento conforme datasheet.
2. Definir SPI compartilhado, CS individual por ADC e estratégia de leitura/varredura.
3. Dimensionar e simular um canal completo de 0–28 V com carga real do ADC e proteção externa.
4. Montar prova de conceito com um ADS8688 e oito front-ends.
5. Medir erro, crosstalk, acomodação e tempo.
6. Replicar a arquitetura para sete ADCs somente após aprovação da prova de conceito.
7. Atualizar BOM e esquemático KiCad após validação.

## Estado
ADS8688 está selecionado como arquitetura V1, mas a BOM, o circuito de entrada e a PCB ainda não estão liberados para compra/fabricação.
