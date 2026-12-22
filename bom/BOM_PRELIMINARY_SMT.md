# BOM preliminar — padrão SMT GS-NEWGEN

| Bloco | Componente/função | Encapsulamento alvo | Observação |
|---|---|---|---|
| Controle | ESP32-WROOM-32 | Módulo SMD castellated | Não usar DevKit na PCB final |
| Aquisição | ADS8688 × 7 | Confirmar package do MPN adquirido | Confirmar dissipação e layout analógico |
| Seleção ADC | Decodificador 3:8 | SOIC/TSSOP SMD compatível | Verificar níveis lógicos e estado seguro |
| Passivos | Resistores de precisão | 0603 inicial | Tolerância/TCR definidos por análise de erro |
| Passivos | Capacitores de desacoplamento | 0603/0805 conforme valor/tensão | Um conjunto local por CI |
| Proteção | TVS/ESD por entrada e alimentação | SMD | Seleção por tensão de trabalho, capacitância e energia |
| Alimentação | DC/DC e LDOs | SMD | Dimensionar perdas, corrente e térmica |
| Interface | Conectores | Preferir SMD reforçado | Validar esforço mecânico e retenção |
| Teste | Test points | Pads SMD | Compatíveis com pogo pins |

BOM de arquitetura, não lista de compra. Nenhum MPN/footprint está aprovado sem consulta ao datasheet e revisão do esquemático.
