# GS-NEWGEN — decisão da interface TFT: SPI (Display Rev A)

## Decisão aprovada
A TFT de 3,5 polegadas será conectada ao ESP32 por SPI. A tela será sem touch e operará totalmente offline na V1.

## Benefícios
- Menor quantidade de sinais de interface que um barramento paralelo de 8 bits.
- Menos GPIOs ocupados, facilitando a seleção individual dos sete ADS8688 e os quatro botões.
- Roteamento e montagem da PCB potencialmente mais simples.
- Adequado para telas de diagnóstico com atualização parcial e páginas de resultados.

## Requisitos de desempenho
A interface deve atualizar apenas regiões alteradas e não bloquear o scheduler de aquisição. O firmware manterá buffers e tarefas/etapas de renderização limitadas. A meta de varredura de 50 pontos em até 2 s deve ser cumprida com a TFT ativa.

## Arquitetura de barramento proposta
- SPI do display: barramento dedicado preferencialmente, se o orçamento de GPIO permitir.
- SPI dos ADS8688: barramento de aquisição separado ou compartilhado apenas após validar modos, frequências, chip-selects e comportamento tri-state de MISO.
- Cada dispositivo ADC terá CS individual ou uma solução de seleção validada.
- Display terá CS próprio, DC, RESET e sinal de backlight conforme módulo real.
- Não atribuir GPIOs nesta revisão.

## Módulo TFT ainda precisa ser escolhido
Antes de fechar o esquemático e footprints, confirmar:
1. Controlador exato (ILI9488 permanece apenas como configuração demonstrativa atual).
2. Resolução nativa e orientação.
3. SPI de 4 fios (SCLK, MOSI, MISO opcional, CS, DC, RESET) ou variante sem MISO.
4. Tensão lógica e necessidade de conversão de nível.
5. Corrente/tensão do backlight e se exige driver externo.
6. Pinout, conector, dimensões e disponibilidade do módulo.
7. Taxa de atualização real no ESP32.

## Regras de montagem
PCB 100% SMD. Sem BGA/CSP/WLCSP/LGA/QFN/DFN. Preferir componentes e conectores com terminais acessíveis para soldagem manual. O módulo TFT pode ser adquirido como módulo pronto; o conector na PCB deve ter retenção mecânica adequada.

## Estado
Interface SPI aprovada como requisito de arquitetura. Controlador, módulo, GPIOs, frequência e topologia final de barramentos continuam pendentes de seleção e validação.
