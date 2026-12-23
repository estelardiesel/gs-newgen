# GS-NEWGEN — integração SPI de sete ADS8688 e orçamento de varredura (Rev C)

## 1. Arquitetura consolidada em avaliação
O sistema final terá sete ADS8688 (56 entradas disponíveis) e 50 pontos lógicos. O ESP32 usa um SPI dedicado à aquisição; a TFT permanece em outro SPI. Para sete ADCs, não usar estrela direta sem buffer.

Topologia preferencial para protótipo de interconexão:
- 74LVC138 (ou equivalente verificado, SOIC/TSSOP) para sete CS ativos baixos; saída 8 reservada.
- 74LVC244 (ou buffer equivalente) para distribuir SCLK e SDI em dois bancos físicos: ADC1–ADC4 e ADC5–ADC7.
- 74LVC151 (mux 8:1, ou equivalente) para selecionar um dos sete sinais SDO individuais e encaminhar ao MISO do ESP32. Não unir os sete SDO diretamente.
- Três linhas de endereço comuns entre decoder e mux; enable do decoder mantido inativo por hardware durante boot. O mux deve ser selecionado antes de habilitar CS.
- SDO individual de cada ADC vai a uma entrada própria do mux.
- Reset/PD comum é uma opção, ainda pendente de análise de sequência e fan-out.

Os MPNs exatos não estão aprovados. Conferir tensão de alimentação, VIH/VIL, VOH/VOL, drive, capacitância, enable polarity, pinout e encapsulamento com terminais expostos.

## 2. Sequência de uma transação
1. Desabilitar o decoder CS.
2. Atualizar A/B/C do endereço do ADC.
3. Atualizar endereço do mux SDO para o mesmo ADC.
4. Aguardar settling/propagação.
5. Habilitar o decoder; somente o CS selecionado pode ficar baixo.
6. Transferir o frame SPI completo.
7. Desabilitar o decoder (CS sobe).
8. Aguardar SDO entrar em Hi-Z conforme datasheet e margem.
9. Avançar para próximo ADC/canal.

A lógica deve garantir que nenhum CS fique baixo durante mudança de endereço. A saída MISO é isolada por mux, não por união dos SDOs.

## 3. Protocolo serial e pipeline
O ADS8688 usa frame serial de 32 clocks. O host envia configuração pelo SDI nos primeiros 16 ciclos; a configuração aplicada em um frame passa a valer na borda de descida de CS subsequente. SDO entrega a conversão conforme o formato de frame selecionado. O driver precisa associar o resultado ao canal efetivamente convertido, considerando a latência do comando de seleção.

Fonte: datasheet TI SBAS582C, seção 8.4.1, figura 72 e seção 8.4.2.2, figura 78:
https://www.ti.com/lit/ds/symlink/ads8688.pdf

## 4. Orçamento de varredura — estimativa de comunicação
Hipótese conservadora inicial: 1 MHz SPI, 32 clocks por frame, modo manual, um frame de seleção/priming adicional por ADC e oito amostras válidas por ADC.
- Frames estimados: 7 × (8 + 1) = 63.
- Tempo serial ideal: 63 × 32 / 1.000.000 = 2,016 ms.
- Somar tempo de CS, troca de mux, processamento, settling analógico e TFT.
- Esse número é apenas o orçamento de transferência SPI, não uma medição de tempo de varredura nem garantia de aquisição correta.

Mesmo multiplicando a estimativa por 20 para acomodar firmware, settling e processamento, o total seria ~40,3 ms. Portanto, a meta de 2.000 ms parece confortável, mas somente será aprovada após ensaio medido no protótipo com todos os canais e atualização da tela simultânea.

O limite de 500 kSPS do ADC é agregado por dispositivo e não significa 500 kSPS por canal. O tempo real depende do modo de scan e do protocolo.

## 5. Modos de varredura a comparar
### Manual scan
- O firmware escolhe canal e faixa.
- Mais explícito e flexível para pontos com diferentes classes e ranges.
- Exige gestão cuidadosa do pipeline e do descarte/priming.

### Auto scan
- O ADC percorre sequência de canais habilitados.
- Pode reduzir overhead de comandos, mas é necessário confirmar sequência, faixa independente por canal e como os resultados são identificados.
- Avaliar em bancada depois do driver manual básico estar validado.

Decisão: implementar primeiro manual scan, por ser mais transparente e simples de depurar; medir auto scan como otimização posterior.

## 6. Mapeamento lógico e pinagem física
O firmware converte logicalIndex 0..49 em device/channel zero-based. Isso apenas aloca slots do conversor. Não significa que os pontos MAIN_01..MAIN_46 já estejam associados a pinos externos da GS. REF01..REF34 são linhas importadas de uma tabela anterior e não equivalem automaticamente à ordem dos 46 pontos requeridos. Os 12 pontos principais sem identificação e AUX_A/B ficam bloqueados para chicote/fabricação.

## 7. Plano de validação da cadeia digital
- Decoder desabilitado no boot: zero CS ativos.
- Em cada endereço 0..6: exatamente um CS ativo.
- Endereço 7: nenhum ADC ativo.
- Mux SDO: MISO acompanha exclusivamente o SDO selecionado.
- Medir SCLK/SDI nos ADCs mais próximos e mais distantes.
- Iniciar em 1 MHz; subir frequência somente após verificar margens e integridade.
- 100.000 transações alternando ADCs, sem falha inexplicada.
- 1.000 varreduras de 56 entradas físicas, verificando canal, timestamp e tempo.
- Repetir com TFT em atualização contínua e alimentação em condições mínimas/máximas especificadas.

## 8. Critério de aprovação
- Sem contenção MISO.
- Sem CS espúrio.
- Sem troca de identidade de canal.
- Nenhuma amostra velha apresentada como atual.
- Todas as 50 entradas configuradas com amostras válidas dentro de 2 s.
- Falhas de um ADC isoladas e sinalizadas sem corromper os outros seis.

## Estado
Rev C estabelece topologia recomendada para protótipo de sete ADCs e orçamento teórico de comunicação. MPN, reset, desacoplamento, esquema de aterramento e front-end analógico continuam sujeitos a cálculo, esquema e ensaio. Não liberar PCB de produção.
