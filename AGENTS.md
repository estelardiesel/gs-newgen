# Instruções de agentes — GS-NEWGEN

Este arquivo complementa `.github/copilot-instructions.md` e deve ser lido por agentes de programação compatíveis.

## Regras rápidas
- Leia `PROJECT_STATUS.md` antes de atuar e siga as instruções específicas em `.github/copilot-instructions.md`.
- O GitHub é a fonte compartilhada de arquivos e decisões; conversas do ChatGPT não são automaticamente acessíveis ao Copilot.
- Não resolva divergências técnicas por suposição. Registre a divergência e solicite revisão.
- GS1/GS2: conectores físicos idênticos, chicote único, seleção manual do perfil HW.
- V1: somente medição DC estática, offline; sem CAN ativo, frequência, pulsos ou acionamento de bobinas.
- Jack do instrumento: 24 V estabilizados nominal; 30 V contínuos máximos.
- PCB: 100% SMD, soldagem manual; proibidos BGA/CSP/WLCSP/LGA/QFN/DFN.
- Nunca ligar à ECU real antes da aprovação documentada dos testes de proteção, referência, alimentação, chicote e front-end.
- Não inventar tolerâncias OK/FAIL, dados de datasheet, simulações ou resultados de bancada.
- Alterações de arquitetura, proteção, alimentação, pinagem e componentes principais exigem revisão humana.
- Trabalhar em branch e propor PR; não fazer merge automaticamente.
