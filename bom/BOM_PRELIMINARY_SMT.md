# BOM preliminar — GS-NEWGEN, montagem manual SMD

A BOM abaixo define famílias de encapsulamento preferenciais, não MPNs aprovados. O MPN e o footprint final dependem da conferência do datasheet e da disponibilidade do fornecedor.

| Bloco | Componente/função | Encapsulamento preferencial | Regra |
|---|---|---|---|
| Controle | ESP32-WROOM-32 | Módulo castellated | Terminais laterais acessíveis; manter keepout da antena |
| Aquisição | ADS8688 × 7 | Pacote gull-wing do MPN selecionado (preferência TSSOP) | Confirmar package code no datasheet antes do footprint |
| Seleção ADC | Decodificador 3:8 | SOIC/TSSOP | Sem QFN |
| Passivos | Resistores de precisão | 0805 preferencial; 0603 opcional | Selecionar tolerância/TCR após orçamento de erro |
| Passivos | Capacitores | 0805 preferencial; 0603 opcional | Tensão nominal e dielétrico conforme circuito |
| Proteção | TVS/ESD | SMA/SMB/SOD-123 ou outro com terminais visíveis | Dimensionar energia, VRWM e capacitância |
| Alimentação | DC/DC/LDO | SOIC, SOT-223, DPAK/TO-252 ou TO-263 | Dimensionar dissipação e soldabilidade |
| Interface | Conectores | SMD com abas de fixação | Reforço mecânico no gabinete |
| Teste | Test points | Pads SMD amplos | Acesso para multímetro e pogo pins |

## Proibições
BGA, CSP, WLCSP, LGA, QFN e DFN não serão usados na V1. Componentes PTH também não serão usados na PCB, salvo exceção formal aprovada (não aplicável a BGA, CSP ou equivalentes, que permanecem proibidos).

## Notas
- 0805 foi escolhido como padrão inicial para facilitar soldagem manual e retrabalho.
- TSSOP/SOIC permitem inspeção visual das juntas.
- Não assumir que todos os MPNs ADS8688 têm o mesmo encapsulamento: validar o código exato da peça antes de desenhar o footprint.
- Esta BOM é preliminar; não comprar nem fabricar com base apenas nela.
