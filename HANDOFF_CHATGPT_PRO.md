# GS-NEWGEN — PACOTE DE RETOMADA PARA OUTRA CONTA CHATGPT

Data: 23/12/2026  
Repositório privado: https://github.com/estelardiesel/gs-newgen

## Instrução inicial para a nova conta
Leia este arquivo, `PROJECT_STATUS.md`, `README.md`, `hardware/design/SIX_BANK_ADG1208_OPA2320_TEST_COUPON_REV_Q.md` e `hardware/design/ONE_BANK_PIN_LEVEL_WIRING_AND_TEST_COUPON_REV_Q1.md`. Audite o repositório e o estado real antes de propor alterações. Não presuma que a memória ou as conversas da conta anterior estejam disponíveis.

Mensagem sugerida para iniciar o novo chat:
“Vamos continuar o GS-NEWGEN. Leia HANDOFF_CHATGPT_PRO.md, PROJECT_STATUS.md, README.md e os documentos Rev Q/Q1. Faça primeiro uma auditoria do estado atual do repositório, identifique divergências e pendências e não altere hardware antes de apresentar a revisão.”

## Objetivo
Desenvolver um instrumento de bancada que automatize a rotina atual de medição com multímetro: alimentar o módulo Mercedes GS e medir tensões DC nos pinos do conector externo, sem abrir a GS para acessar o conector internamente. O objetivo é ganhar tempo na identificação de pinos com tensões anormais, não criar um equipamento de diagnóstico universal.

## Requisitos confirmados
- GS1 e GS2 têm conectores físicos exatamente iguais; muda apenas o HW/revisão do módulo.
- Um único chicote/conjunto de conectores; selecionar manualmente GS1 HW ou GS2 HW na TFT.
- Fonte externa estabilizada nominal de 24 V; máximo contínuo no jack: 30 V.
- Consumo informado de GS em perfeito funcionamento: 90–110 mA; não confundir com corrente disponível nos pinos ou consumo do instrumento.
- V1 somente medições DC estáticas. Sem CAN, decodificação de protocolo, frequência, captura de pulsos, acionamento de bobinas/solenoides, injeção de corrente ou continuidade.
- Totalmente offline nesta fase.
- ESP32-WROOM-32 DevKit e TFT 3,5" sem touch.
- PCB 100% SMD e soldável manualmente. Proibidos BGA/CSP/WLCSP/LGA/QFN/DFN; preferir passivos 0805/1206 e CIs SOIC/TSSOP/SOT-23 com terminais laterais.
- O usuário tem formação em Engenharia Elétrica e quer desenvolvimento técnico integrado e aprofundado, sem fragmentar excessivamente ou cortar funcionalidades sem justificativa e autorização.

## Dados GS1/GS2
- GS2: 50 posições físicas, quatro posições X (13,18,41,48) não medidas, 45 referências numéricas e pino 16 identificado como OSCILA.
- GS1: 35 registros mapeados na fonte atual.
- Conector fisicamente igual não garante, por si só, que rótulos antigos GS1 A/B correspondam à numeração GS2. Conferir desenho, orientação e continuidade do chicote antes de fechar mapeamento físico.
- Pino 16 GS2: apenas observar valores estáticos repetidos/variação; não fazer medição de frequência.
- Fotos originais podem conter marca d'água; não publicar ou redistribuir.

## Arquitetura de aquisição em estudo — Rev Q/Q1
Documentos:
- `hardware/design/SIX_BANK_ADG1208_OPA2320_TEST_COUPON_REV_Q.md`
- `hardware/design/ONE_BANK_PIN_LEVEL_WIRING_AND_TEST_COUPON_REV_Q1.md`

Proposta, ainda NÃO validada:
- Seis ADG1208 8:1 SOIC-16, capacidade de 48 canais.
- Três OPA2320 duplos SOIC-8, seis buffers.
- Um ADS8688 TSSOP-38, usando seis entradas analógicas independentes; duas ficam disponíveis.
- A0/A1/A2 compartilhados; saídas de cada banco independentes.
- Primeira PCB deve ser apenas cupom de um banco de oito canais; só escalar após ensaios.
- Divisor por canal: dois resistores de 5,1 MΩ em série e dois resistores de 470 kΩ em paralelo.
- Cálculo ideal: Rtop=10,2 MΩ; Rbottom=235 kΩ; razão K≈0,0225208; Rin≈10,435 MΩ; Rth do nó≈229,7 kΩ.
- 30 V no pino → aproximadamente 0,6756 V no nó; 24 V → 0,5405 V.
- Buffer após o mux isola o divisor da impedância de entrada do ADS8688, desde que a topologia seja confirmada.
- ADG1208 proposto com +12V_MUX; OPA2320 com +3V3_A; ADS8688 com AVDD 5 V e IOVDD 3,3 V.

Atenção: Rev Q/Q1 é proposta de engenharia, não esquemático liberado. Verificar datasheets atuais, MPNs exatos, encapsulamentos, pinagem terminal a terminal, limites absolutos, corrente de fuga máxima, desacoplamento, lógica EN e endereçamento antes de energizar. A pinagem escrita em Q1 precisa de revisão independente.

## Alimentação
- Entrada do instrumento 24–30 V contínuos, fonte estabilizada.
- Trilhos em estudo: +12V_MUX, +5V_A, +3V3_A e +3V3_D.
- LMR51606 proposto para +12V_MUX, mas variante, frequência, indutor, capacitores, bootstrap, carga leve e térmica não foram fechados.
- Feedback do LMR51606 usa referência de 0,8 V, não 0,6 V.
- 95,3 kΩ / 6,8 kΩ foi par candidato; cálculo ideal: 0,8×(1+95,3/6,8)≈12,012 V (não 12,035 V). Confirmar recomendação de resistores e MPN/variante do regulador.
- Não misturar sem auditoria com power tree histórico de 5 V/3,3 V descrito no README e BOM.

## Proteção — pendente crítica
- Proteção contra inversão, sobrecorrente, surtos, backfeed e proteção de cada canal não estão fechadas.
- SMBJ33A foi apenas candidato; não é aprovado como clamp único. Vclamp pode exceder os limites absolutos de componentes downstream.
- Definir perfil real de transientes; 30 V contínuos não equivale a imunidade a surtos.
- Não colocar diodos/TVS comuns nos nós de alta impedância sem quantificar fuga.
- Não conectar à ECU real antes de validar proteção, referência, alimentação, sequenciamento, chicote e cupom em bancada.

## Referência de terra
Medir em relação ao mesmo ponto de referência usado pelo multímetro na rotina real. Não assumir equivalência entre chassis, negativo da fonte, linha 31, terra da ECU, AGND e DGND. Definir retorno analógico e corrente de alimentação no esquemático.

## Firmware e interface
- ESP32-WROOM-32 DevKit, TFT 3,5" sem touch, offline.
- Firmware atual é demonstrativo; valores fictícios devem ser identificados como SIMULAÇÃO.
- Aquisição real ainda não integrada/validada.
- Não definir GPIOs antes de revisar pinout ESP32, SPI do ADS8688 e TFT.
- Perfis GS1_HW e GS2_HW separados e rastreáveis às tabelas.
- Exibir leitura, referência e diferença; não inventar limites OK/FAIL sem tolerâncias validadas.

## Estado real em 23/12/2026
- Requisitos funcionais principais documentados.
- Conector comum GS1/GS2 confirmado pelo usuário.
- Tabelas de referência registradas no repositório; conferir arquivos e mapeamento físico.
- Rev Q/Q1 é candidata, não validada.
- Divisor calculado matematicamente, sem ensaio físico.
- Alimentação 12 V preliminar, sem cálculo completo de passivos.
- Proteção principal e dos canais não fechada.
- Esquemático KiCad do cupom não concluído.
- Simulação/ ERC/DRC não comprovados.
- Firmware demonstrativo sem aquisição real.
- PCB não liberada; não comprar componentes com base apenas nas propostas.

## Próximas tarefas, na ordem
1. Auditar repositório, branches, README, BOM e revisões; resolver contradição do README que ainda aponta Rev P enquanto Rev Q/Q1 é mais recente.
2. Conferir datasheets oficiais e códigos de pedido de ADG1208, OPA2320, ADS8688 e LMR51606.
3. Revisar pinagem Q1 terminal a terminal.
4. Fechar orçamento de erro, fuga dos sete canais inativos, temperatura, contaminação e repetibilidade.
5. Dimensionar power tree 24–30 V → 12 V, 5 V, 3,3 V.
6. Definir perfil de transientes e coordenar fusível, proteção reversa, TVS e proteção por canal.
7. Confirmar referência de terra e mapeamento físico GS1/GS2.
8. Criar esquemático KiCad do cupom de oito canais, com test points e footprints manuais.
9. Executar ERC/DRC e revisar footprints.
10. Simular e testar com fonte limitada em corrente e multímetro.
11. Validar linearidade, erro, crosstalk, settling, falhas individuais, temperatura, desligamento e backfeed.
12. Só então expandir para 48 canais e integrar firmware definitivo.

## Protocolo de continuidade
Na nova conta, conectar o GitHub que tenha acesso ao repositório privado `estelardiesel/gs-newgen`. A nova conta não recebe automaticamente conversas/memórias da conta anterior; estes arquivos são a fonte de contexto. Ao final de cada sessão, atualizar `PROJECT_STATUS.md` e este handoff com decisões, cálculos, arquivos, testes reais e pendências.

Regra de trabalho: blocos técnicos completos, sem simplificações prematuras. Toda mudança de arquitetura, proteção, alimentação, pinagem ou componente principal exige justificativa, datasheet e revisão humana. Nunca afirmar teste ou validação sem evidência.
