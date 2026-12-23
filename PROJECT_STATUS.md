# GS-NEWGEN — estado consolidado do projeto

Última consolidação documental: 2026-12-23.
Repositório: `estelardiesel/gs-newgen`.
Branch de integração Copilot: `chore/copilot-agent-integration`.

## Objetivo
Desenvolver um instrumento de bancada que automatize a medição de tensões DC estáticas dos pinos externos de módulos Mercedes-Benz GS, evitando abrir o módulo para medir internamente com multímetro.

## Requisitos confirmados pelo usuário
- GS1 e GS2 têm exatamente os mesmos conectores físicos; a única diferença é o HW/revisão do módulo.
- Um único chicote e adaptador externo para ambos.
- Perfil GS1 HW ou GS2 HW selecionado manualmente na TFT.
- Fonte externa estabilizada nominal de 24 V.
- Tensão contínua máxima no jack: 30 V.
- Consumo normal informado de GS funcional: 90–110 mA; não representa corrente disponível nos pinos.
- V1 totalmente offline.
- TFT 3,5" sem touch.
- Medições somente de tensões estáticas; pino 16 da tabela GS2 é descrito como OSCILA e deve ser observado por leituras estáticas repetidas, sem medição de frequência.
- PCB inteiramente SMD e adequada à soldagem manual dos primeiros protótipos.
- Não usar BGA, CSP, WLCSP, LGA, QFN ou DFN. Preferir passivos 0805/1206 e CIs SOIC/TSSOP/SOT-23 com terminais laterais.

## Escopo funcional V1
Incluído:
- Seleção manual GS1 HW/GS2 HW.
- Aplicação da tabela de referência correspondente.
- Leitura sequencial de tensões DC.
- Apresentação de valor medido, referência e diferença.
- Sinalização de pinos X como não utilizados.
- Identificação especial do pino GS2 16 como oscilante.
- Relatório de pinos para inspeção técnica.

Excluído nesta fase:
- Comunicação ou decodificação CAN.
- Frequência, osciloscópio ou captura de pulsos.
- Teste de bobinas/solenoides ou acionamento de cargas.
- Injeção de corrente e teste de continuidade.
- Wi-Fi/Bluetooth em operação.

## Referências de pinagem
- Tabela GS2 transcrita: `data/reference/gs2_static_voltage_reference.csv`; 50 posições, 4 X (13, 18, 41, 48), 45 referências numéricas e pino 16 OSCILA.
- Mapeamento GS1 existente: `docs/mapeamento-pinos-externos-gs1.csv`; atualmente 35 registros mapeados.
- Embora os conectores sejam fisicamente idênticos, a correspondência entre rótulos antigos GS1 A/B e numeração GS2 1–50 precisa ser reconciliada com desenho/orientação antes de finalizar o chicote. Isso é conferência documental, não motivo para criar adaptadores diferentes.

## Arquitetura de aquisição em estudo — Rev Q/Q1
Documento principal: `hardware/design/SIX_BANK_ADG1208_OPA2320_TEST_COUPON_REV_Q.md`.
Ligação pino a pino e cupom: `hardware/design/ONE_BANK_PIN_LEVEL_WIRING_AND_TEST_COUPON_REV_Q1.md`.

Proposta registrada:
- Capacidade de 48 posições: seis ADG1208 8:1, em bancos de oito.
- Três OPA2320 duplos para seis buffers.
- Um ADS8688 usando seis entradas analógicas.
- Endereços A0–A2 compartilhados; cada banco possui saída independente bufferizada.
- Divisor por canal: 2×5,1 MΩ em série e 2×470 kΩ em paralelo; cálculo preliminar de impedância de entrada ≈10,435 MΩ.
- ADG1208 exige alimentação interna regulada de 12 V na topologia proposta.
- Primeira placa deve ser somente um banco de oito entradas (cupom), antes de replicar seis bancos.

**Estado:** arquitetura candidata para prototipagem, NÃO validada. Não tratar como esquemático final, BOM aprovada ou PCB liberada. A documentação Q1 contém pinagem proposta; conferir cada pino e condição de operação nos datasheets oficiais atuais antes de desenhar ou energizar.

## Divergência documental que exige saneamento
O `README.md` ainda contém trechos antigos que identificam Rev P/ADG706 como vigente e também referências de aquisição anteriores. A Rev Q/Q1 foi registrada posteriormente, mas a atualização consolidada do README precisa ser revisada. Não copiar decisões antigas do README sem comparar com Rev Q/Q1.
Também existem estudos anteriores sobre muxes/divisores (Rev M, O, P); preservar como histórico, sem misturar suas BOMs com a proposta Q.

## Firmware e interface
- ESP32-WROOM-32 DevKit é a plataforma inicial.
- TFT 3,5" sem touch.
- O firmware de interface ainda é demonstrativo; valores fictícios precisam estar marcados como SIMULAÇÃO.
- Não há aquisição real integrada ou validada.
- SPI e periféricos devem seguir pinout real documentado; não presumir GPIOs.
- Aplicação e tabelas funcionam offline.

## Alimentação e segurança
- A entrada do instrumento é 24–30 V DC contínuos, não ligação direta à bateria automotiva.
- A alimentação do instrumento é independente da alimentação fornecida ao módulo GS.
- A arquitetura inclui estudos de entrada protegida e conversores; consultar documentos em `hardware/design/` e BOM preliminar.
- A alimentação regulada para a ECU GS e a fonte interna do instrumento são blocos distintos.
- Proteção contra surtos/transientes, polaridade reversa, backfeed, referência de terra e sequenciamento ainda exigem validação.
- Não conectar a ECU real até a aprovação documentada do front-end, proteção, referência, alimentação e chicote.

## Estado de maturidade
- Requisitos principais: documentados.
- Tabelas de referência: registradas, correspondência final de numeração ainda em conferência.
- Arquitetura analógica: candidata Rev Q/Q1.
- Cupom de oito canais: especificado em documento, ainda não fabricado/testado.
- Firmware: demonstrativo, sem aquisição real.
- Simulação elétrica: não declarar concluída sem arquivos/resultados reproduzíveis.
- PCB definitiva: não liberada.
- Compra/fabricação: não autorizadas por esta documentação.

## Próxima tarefa técnica recomendada
1. Sanear README e BOM para eliminar contradições entre revisões.
2. Conferir pinagem e condições elétricas dos ADG1208, OPA2320, ADS8688 e regulador 12 V pelos datasheets oficiais.
3. Revisar o circuito de proteção/transientes e o power tree.
4. Criar esquemático KiCad do cupom de oito canais, com test points e footprints manuais.
5. Executar ERC/DRC e revisão de pinagem antes de montar.
6. Ensaiar com fonte de bancada limitada em corrente e multímetro; não usar ECU real antes da aprovação.

## Protocolo de colaboração ChatGPT + Copilot
- ChatGPT atua como apoio de arquitetura, cálculos, revisão e documentação.
- GitHub Copilot atua como assistente de implementação, edição e testes no repositório.
- Ambos devem trabalhar sobre os mesmos arquivos e registrar decisões por commits/PRs.
- O Copilot não tem acesso automático ao histórico de conversas do ChatGPT; este arquivo é o resumo operacional compartilhado.
- Nenhuma IA deve fazer merge de mudanças de hardware/segurança sem revisão humana do responsável pelo projeto.
