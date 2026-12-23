# GS-NEWGEN — arquitetura de interconexão para 7 × ADS8688 (Rev B)

## Decisão de projeto em avaliação
Não conectar os sete ADS8688 diretamente em uma estrela SPI sem buffers. O datasheet TI descreve a topologia estrela com SCLK/SDI paralelos e SDO compartilhado, mas recomenda no máximo quatro dispositivos nessa topologia sem buffers adicionais. Para sete dispositivos, a distribuição elétrica deve ser segmentada e validada.

Fonte primária: TI ADS8684/ADS8688 datasheet SBAS582C, seção 8.4.2.2, figura 78, e seção 7.6:
https://www.ti.com/lit/ds/symlink/ads8688.pdf

## Alternativas comparadas
### A — Estrela direta (rejeitada para 7 unidades)
- SCLK e SDI diretamente aos sete ADCs.
- SDOs ligados em uma única linha compartilhada.
- CS individual.
- Vantagem: poucos componentes.
- Desvantagem: excede a recomendação TI de até quatro dispositivos sem buffer; maior carga capacitiva e pior margem de temporização.

### B — Estrela com buffers e SDO compartilhado (alternativa)
- Distribuir SCLK e SDI por buffers digitais em bancos.
- CS individual por decoder.
- SDO em barramento comum, confiando no tri-state de dispositivos com CS alto.
- Exige validação de carga total do SDO, tempos de habilitação e contenção.

### C — Estrela segmentada, SDOs individuais e mux de retorno (arquitetura preferida para protótipo de sete ADCs)
- SCLK e SDI saem do ESP32 e passam por buffers digitais, distribuídos em dois bancos físicos: ADC1–ADC4 e ADC5–ADC7.
- Cada ADS8688 recebe CS individual gerado por decoder 3:8, com enable fail-safe inativo durante reset/boot.
- Cada SDO segue em trilha independente até um multiplexador digital 8:1 (7 entradas usadas, uma reserva), cuja saída retorna ao MISO do ESP32.
- O endereço do decoder e do mux é comum. A sequência do firmware é: desabilitar CS; atualizar endereço; selecionar MISO; aguardar settling; habilitar somente o CS correspondente; executar frame SPI; desabilitar CS; aguardar SDO disable; então avançar.
- Assim, não há sete saídas SDO conectadas eletricamente entre si. O mux escolhe explicitamente o SDO do ADC selecionado.
- Os buffers SCLK/SDI reduzem a carga vista pelo ESP32 e permitem segmentar o fan-out. A quantidade e modelo final dos buffers dependem de análise de fan-out, capacitância, slew rate e timing.

### D — Daisy-chain
- A família ADS8688 suporta daisy-chain, com conexão SDO/DAISY conforme figura de aplicação da TI.
- Pode reduzir CS individual e permitir aquisição sincronizada dos dispositivos, mas exige frames maiores e firmware específico de cadeia.
- Manter como alternativa de avaliação; não misturar a topologia daisy com o modo standalone da placa piloto.

## Blocos lógicos propostos
1. ESP32 ADC_SPI_SCLK / ADC_SPI_MOSI.
2. Buffer digital SCLK, saídas segmentadas em dois bancos.
3. Buffer digital SDI, saídas segmentadas em dois bancos.
4. Decoder CS 3:8, saídas ativas baixas para ADC1–ADC7; Y7 reservado.
5. Mux SDO 8:1, entradas independentes de ADC1–ADC7; entrada 8 reservada.
6. ADC_SPI_MISO vindo da saída do mux.
7. Linha RESET/PD dos ADCs: decidir entre reset comum com distribuição controlada ou reset individual; garantir níveis e sequência de power-up.
8. Pino DAISY de cada ADC: estado definido conforme modo star/standalone, não deixar flutuante.

## Sequência segura de seleção
1. CS decoder desabilitado.
2. Atualizar os três bits de endereço.
3. Atualizar endereço do mux SDO.
4. Aguardar tempo de propagação e settling.
5. Habilitar decoder: apenas um CS deve ir baixo.
6. Executar a transação SPI completa.
7. Elevar CS/desabilitar decoder.
8. Aguardar o tempo de SDO Hi-Z especificado (10 ns máximo no datasheet, acrescido de margem de projeto).
9. Selecionar próximo dispositivo.

O decoder e mux precisam compartilhar endereço, mas seus enables devem ser organizados para que a saída MISO seja selecionada antes do ADC começar a dirigir SDO.

## Componentes e montagem
- Priorizar versões SOIC/TSSOP com terminais expostos e soldáveis manualmente.
- Evitar BGA, CSP, WLCSP, LGA, QFN e DFN.
- Não selecionar MPN até confirmar VCC, VIH/VIL, tolerância de entrada, drive, fan-out, capacitância e timing.
- Possíveis famílias a avaliar: 74LVC/74AHC para buffers/decoder/mux; verificar datasheet do componente exato.
- Manter resistores de série opcionais nos clocks como posições DNP/ajustáveis, após simulação e teste de integridade.

## Placa piloto PILOT-ADC8
- Um único ADS8688 em modo standalone.
- CS controlado diretamente por GPIO.
- Sem decoder e sem mux SDO.
- SPI dedicado e pontos de teste em SCLK, SDI, SDO e CS.
- Essa placa valida driver, protocolo, canalização, front-end e calibração; não valida o fan-out de sete ADCs.

## Orçamento de desempenho
O datasheet especifica até 17 MHz SCLK, 500 kSPS agregado e tempos de aquisição/conversão definidos na seção 7.6. O orçamento de 2 s para 50 pontos é amplo, mas a estimativa final deve considerar tamanho de frame, priming do pipeline, troca de dispositivo, settling do front-end, média/filtragem e TFT. Não declarar o tempo real antes de medir no protótipo.

## Testes de validação da interconexão
1. Verificar decoder: exatamente zero CS ativos quando desabilitado e no máximo um CS baixo quando habilitado.
2. Verificar mux: MISO acompanha somente o SDO selecionado.
3. Verificar SDO de todos os outros ADCs não influencia MISO.
4. Capturar SCLK/SDI no ADC mais distante e verificar slew, overshoot, ringing e setup/hold.
5. Testar 1 MHz inicialmente; subir em passos somente após capturas estáveis.
6. Executar 100 mil transações alternando ADCs, sem corrupção de dados.
7. Executar varreduras de todos os 56 canais e registrar tempo, erros e temperatura.
8. Validar reset/boot com ADCs desligados/ligados em sequências diferentes.

## Estado
Arquitetura C recomendada para estudo da placa de sete ADCs. Não é esquemático liberado. MPNs, valores de resistores série, topologia RESET e valores de desacoplamento precisam ser definidos em revisão esquemática e teste.
