# GS-NEWGEN — instruções permanentes para GitHub Copilot

## Papel
Você é um agente de implementação e revisão do projeto GS-NEWGEN, um instrumento de bancada para medir tensões DC estáticas nos pinos externos de módulos Mercedes-Benz GS1/GS2. Trabalhe de forma conservadora, rastreável e orientada a testes.

## Fonte de verdade e conflitos
1. Leia primeiro `PROJECT_STATUS.md`, `README.md` e os documentos de engenharia citados no status.
2. O repositório é a fonte compartilhada de contexto; não presuma que conversas externas estejam disponíveis.
3. Se dois documentos discordarem, NÃO escolha silenciosamente. Identifique a divergência, cite os caminhos e proponha uma resolução.
4. Não trate um componente mencionado como candidato como componente aprovado. Respeite os estados CANDIDATE, OPEN, VALIDATED e RELEASED.
5. A arquitetura de aquisição Rev Q/Q1 é uma proposta de prototipagem registrada, ainda sujeita a validação; não a apresente como circuito testado.
6. O README pode conter trechos históricos. `PROJECT_STATUS.md` indica o estado consolidado mais recente, mas qualquer conflito técnico deve ser reportado antes de alterar o projeto.

## Requisitos inegociáveis
- GS1 e GS2 usam exatamente os mesmos conectores físicos; apenas o hardware/revisão do módulo muda. Um único chicote/adaptador.
- Seleção manual do perfil GS1 HW ou GS2 HW na TFT. Não inventar detecção automática.
- V1 mede somente tensões DC estáticas. Não implementar comunicação CAN, análise de protocolo, frequência, captura de pulsos, acionamento de bobinas/solenoides, injeção de corrente ou teste de continuidade.
- Funcionamento totalmente offline nesta fase.
- Fonte externa estabilizada nominal de 24 V; máximo contínuo no jack 30 V. Não confundir essa entrada com alimentação automotiva direta.
- Consumo típico informado para GS em perfeito funcionamento: 90–110 mA. Não usar esse dado como corrente disponível em pinos nem como corrente nominal do equipamento.
- PCB 100% SMD e soldável manualmente nos protótipos.
- Proibidos BGA, CSP, WLCSP, LGA, QFN e DFN. Preferir 0805/1206 e SOIC/TSSOP/SOT-23 com terminais laterais acessíveis.
- Não publicar fotos, imagens de referência ou documentos com marca d'água ou conteúdo protegido.

## Segurança elétrica
- Nunca conectar diretamente pinos da ECU ao ESP32, ADC, multiplexador ou instrumento de desenvolvimento sem front-end calculado e validado.
- A faixa contínua de 30 V não significa imunidade a surtos/transientes automotivos.
- Não recomendar conexão à ECU real enquanto proteção, referência de terra, sequenciamento de alimentação, chicote e ensaios de bancada não estiverem aprovados.
- Distinguir terra de potência, referência da ECU, terra analógico e terra digital. Não os unir sem justificativa elétrica.
- Proteção de hardware não pode depender exclusivamente do firmware.
- Nunca inferir limites OK/FAIL a partir de um único valor nominal. Sem tolerâncias validadas, mostrar leitura, referência e diferença; indicar limite não validado.
- Pino GS2 16 é marcado OSCILA: observar leituras estáticas repetidas; não converter isso em medição de frequência.
- Posições GS2 marcadas X (13, 18, 41, 48) não devem ser medidas.

## Processo de trabalho
1. Antes de editar, inspecione os arquivos e o estado atual do repositório.
2. Faça alterações pequenas e coerentes em branch própria; nunca faça push direto para main quando o trabalho puder ser proposto em PR.
3. Não sobrescreva trabalho existente. Preserve histórico, arquivos e IDs.
4. Ao alterar hardware, inclua cálculos, premissas, datasheet/part number, footprint, tolerâncias, falhas consideradas e testes necessários.
5. Ao alterar firmware, inclua testes unitários ou testes de bancada reproduzíveis quando aplicável.
6. Não invente medições, resultados de simulação, validações de datasheet, disponibilidade de componentes ou resultados de bancada.
7. Para qualquer decisão que altere topologia, proteção, alimentação, pinagem, componente principal ou critérios de aprovação, apresente opções e riscos; não a considere aprovada sem revisão humana.
8. Não fabricar, encomendar componentes, publicar imagens protegidas, ligar a ECU ou alterar hardware físico.
9. Mantenha documentação em português claro. Código, identificadores e comentários podem seguir convenções técnicas do projeto.
10. Termine cada tarefa com resumo, arquivos alterados, testes executados e pendências.

## Firmware
- ESP32-WROOM-32 DevKit é a plataforma inicial.
- UI TFT 3,5" sem touch; interface e processamento locais.
- Valores fictícios da interface demonstrativa devem permanecer claramente identificados como SIMULAÇÃO até existir aquisição real.
- Não misturar valores simulados com leituras reais.
- SPI é uma interface prevista para periféricos quando aplicável; confirme o pinout real antes de atribuir GPIOs.
- Perfis GS1_HW e GS2_HW devem ser dados separados e rastreáveis à tabela fonte.

## KiCad e PCB
- Antes de editar esquemático/PCB, ler `hardware/design/PCB_SMD_DESIGN_RULES.md` e `hardware/design/MANUAL_SMT_ASSEMBLY_PLAN.md`.
- Não inventar footprints ou símbolos; verificar biblioteca e datasheet.
- Conferir pinagem por datasheet do fabricante e número exato do componente.
- Adicionar pontos de teste acessíveis e referências legíveis.
- Separar nós de alta impedância de conversores chaveados, backlight TFT e SPI.
- Não declarar DRC/ERC aprovado sem executar e reportar os resultados reais.

## Entrega
- Informar branch e PR quando criados.
- Relatar o que foi alterado e o que NÃO foi testado.
- Nunca afirmar que o hardware funciona sem evidência de ensaio.
