# GS-NEWGEN — PROJECT STATUS
Atualizado em 23/12/2026. Documento de transferência: `HANDOFF_CHATGPT_PRO.md`.

## Objetivo e requisitos
Instrumento de bancada para medir tensões DC estáticas nos pinos externos GS1/GS2, automatizando a rotina de multímetro sem abrir a GS. Conectores físicos GS1/GS2 iguais; chicote único; seleção manual de perfil HW. Fonte externa estabilizada 24 V nominal, 30 V contínuos máximos no jack. Offline. ESP32-WROOM-32 DevKit + TFT 3,5" sem touch. Sem CAN, frequência, pulsos, bobinas, injeção de corrente ou continuidade. PCB 100% SMD, soldagem manual; sem BGA/CSP/WLCSP/LGA/QFN/DFN.

## Aquisição Rev Q/Q1 — candidata, não validada
6×ADG1208 8:1 SOIC-16, 3×OPA2320 dual SOIC-8, 1×ADS8688 TSSOP-38 usando seis entradas. Primeiro cupom de 8 canais. Divisor por canal 2×5,1MΩ em série + 2×470kΩ em paralelo; K≈0,0225208; Rin≈10,435MΩ; 30V→0,6756V. Documentos:
- `hardware/design/SIX_BANK_ADG1208_OPA2320_TEST_COUPON_REV_Q.md`
- `hardware/design/ONE_BANK_PIN_LEVEL_WIRING_AND_TEST_COUPON_REV_Q1.md`
Não fabricar nem conectar à ECU antes de conferir datasheets/pinagens, proteção, terra e ensaios.

## Alimentação e proteção
+12V_MUX com LMR51606 é candidato; variante, indutor, capacitores, bootstrap e térmica pendentes. Feedback usa 0,8V; par 95,3kΩ/6,8kΩ resulta ~12,012V ideal. Power tree e proteção 24–30V precisam auditoria. SMBJ33A não aprovado como clamp único. Referência de terra ainda aberta.

## Firmware/PCB
Firmware demonstrativo; aquisição real não integrada. KiCad cupom de 8 canais não concluído. Sem simulação/ERC/DRC ou ensaio de bancada comprovados. PCB não liberada.

## Próximas tarefas
Auditar revisões/README/BOM; validar MPNs e datasheets; revisar pinagem Q1; orçamento de erro/fuga; fechar power tree e proteção; confirmar terra e pinagem física; desenhar cupom KiCad; executar ERC/DRC e ensaios; escalar para 48 canais apenas após aprovação.

Detalhes completos e mensagem para retomar na nova conta: `HANDOFF_CHATGPT_PRO.md`.
