# CONTINUIDADE E ESTADO ATUAL — LEIA PRIMEIRO

**Pacote de transferência para outra conta ChatGPT:** [HANDOFF_CHATGPT_PRO.md](HANDOFF_CHATGPT_PRO.md)  
**Estado resumido:** [PROJECT_STATUS.md](PROJECT_STATUS.md)

Atenção: este README contém histórico de decisões e revisões anteriores, incluindo trechos antigos que indicam Rev P como vigente. Para retomar o projeto, use primeiro HANDOFF_CHATGPT_PRO.md e PROJECT_STATUS.md. A arquitetura de aquisição mais recente registrada é Rev Q/Q1 (ADG1208 + OPA2320 + ADS8688), ainda candidata e não validada. Não misture BOMs ou decisões de revisões antigas sem auditoria.

**Estado de maturidade:** não há liberação de fabricação, compra de componentes ou conexão à ECU real. O cupom de oito canais, proteção, referência de terra, power tree e firmware de aquisição ainda precisam de validação.

---

# GS-NEWGEN — analisador de módulos Mercedes-Benz GS

Repositório privado de desenvolvimento do instrumento de medição e diagnóstico passivo de módulos GS.

## Escopo V1 — arquitetura vigente (Rev P)
- Uma unidade principal e um único chicote/conjunto de conectores para GS1 HW e GS2 HW; o usuário confirmou que os conectores são exatamente iguais e que só muda o hardware do módulo.
- Seleção manual do perfil GS1 HW ou GS2 HW na TFT; não há identificação automática do hardware.
- Medição exclusivamente de tensões DC estáticas nos pinos externos, reproduzindo a rotina atual de multímetro sem abrir o módulo.
- GS2: 50 posições físicas, 4 marcadas X e não medidas, 45 referências numéricas e pino 16 marcado OSCILA; 46 posições observadas.
- GS1: 35 registros mapeados na fonte atual.
- Capacidade prevista: 48 canais sequenciais (3 multiplexadores 16:1) e um ADC ADS8688 candidato.
- Multiplexador preferencial em estudo: ADG706 TSSOP-28, baixa fuga; CD74HC4067 deixa de ser preferencial por fuga de canal.
- Front-end de alta impedância em estudo: 2×5,1MΩ em série e 2×470kΩ em paralelo por canal, com carga de entrada de 1MΩ do ADS8688 incluída no cálculo.
- Resolução de apresentação planejada: 0,1V; tolerâncias de aprovação serão estabelecidas por comparação com multímetro e módulos conhecidos.
- Sem frequência, captura de pulsos, análise de protocolo CAN, acionamento de solenoides ou injeção de corrente.
- Firmware e tabelas funcionam totalmente offline.
- Nenhuma conexão à ECU real antes da validação da alimentação, proteção, referência de terra, front-end e chicote.

Documentação vigente de aquisição: `hardware/design/LOW_LEAKAGE_MUX_AND_HIGH_IMPEDANCE_INPUT_REV_P.md`. Essa revisão prevalece sobre as propostas antigas de multiplexador/divisor nas revisões M e O.

## Alimentação do instrumento
- Fonte externa: fonte DC estabilizada nominal de 24 V.
- Faixa contínua admitida no jack: 24–30 V DC.
- O perfil de transientes da fonte e do cabo ainda será qualificado em bancada; não ligar diretamente a bateria ou barramento automotivo.
- A alimentação do instrumento é independente da alimentação da ECU GS.
- A faixa de medição de 0–28/30 V dos pontos da ECU não define a faixa de entrada do jack.
- Árvore preliminar proposta: entrada protegida → 5 V para AVDD dos ADS8688 → 3,3 V para ESP32 e lógica digital.
- Ver hardware/design/GS_NEWGEN_POWER_TREE_AND_BUDGET_REV_A.md.
- Ver hardware/design/INPUT_PROTECTION_24_30V_REV_A.md, hardware/design/POWER_SCHEMATIC_CONNECTIVITY_SPEC_REV_A.md e hardware/design/POWER_IC_PIN_MAP.csv.
- BOM preliminar: bom/POWER_STAGE_PRELIMINARY.csv (itens candidatos, não liberados para compra).

## Referência de corrente da GS
- Corrente normal de consumo do módulo GS em perfeito funcionamento informada para o projeto: aproximadamente 90–110 mA.
- Esse valor descreve o consumo observado do módulo em sua condição de funcionamento e NÃO representa corrente disponível em pinos individuais, capacidade de alimentação de sensores ou limite de corrente para o instrumento.
- Não usar esse valor como especificação de dimensionamento do jack ou da alimentação interna do GS-NEWGEN.

## Regras de segurança elétrica
- Não conectar sinais da ECU diretamente ao ESP32, ao adaptador MRD068A ou a qualquer entrada ADC sem front-end calculado e validado.
- Proteção de sobrecorrente deve existir em hardware, independente do firmware.
- A faixa funcional 0–28/30 V DC não representa imunidade a transientes automotivos.
- Alimentações, terras de potência, retornos de sensores e referências analógicas devem ser tratados conforme a classe do sinal; não unir indiscriminadamente.
- Nenhuma conexão à ECU real antes de validar alimentação, proteção, front-end e pinagem do chicote.

## Requisitos obrigatórios de fabricação
- PCB 100% SMD.
- Preparada para soldagem manual nos primeiros protótipos.
- Proibidos BGA, CSP, WLCSP, LGA, QFN e DFN na V1.
- Preferir passivos 0805 e circuitos integrados SOIC/TSSOP com terminais acessíveis.
- Ver hardware/design/PCB_SMD_DESIGN_RULES.md e hardware/design/MANUAL_SMT_ASSEMBLY_PLAN.md.

## Hardware disponível / referências
- ESP32-WROOM-32 DevKit para desenvolvimento inicial.
- Adaptador de bornes MRD068A disponível, fora do caminho de medição protegido.
- Módulo MCP2515 existente no laboratório, fora da arquitetura V1 (não haverá comunicação CAN ativa).

## Arquitetura e documentação
- firmware/: firmware ESP32 e interface demonstrativa.
- hardware/design/: arquitetura elétrica e decisões de engenharia.
- hardware/reference/: pinagem e inventários de referência.
- hardware/kicad/: esquemáticos e PCB.
- hardware/test/: planos e resultados de bancada.
- simulation/: simulações eletrônicas.
- display/: interface e configuração TFT.
- bom/: lista de materiais.

## Estado atual
O firmware de interface ainda é demonstrativo e usa valores fictícios explicitamente identificados como simulação. Ainda não há aquisição real integrada. A arquitetura dos sete ADS8688, front-ends, proteção e alimentação permanece em desenvolvimento e validação. Não conectar à ECU real antes da aprovação dos ensaios de bancada.


## Alimentação regulada da ECU
A entrada 24–30 V requer um ramo buck-boost independente para manter 24 V regulados no conector GS. Consultar `hardware/design/ECU_24V_BUCK_BOOST_ARCHITECTURE_REV_A.md` e `hardware/design/ECU_24V_LTC3780_SSOP24_ENGINEERING_STUDY_REV_B.md`. A BOM em `bom/POWER_STAGE_PRELIMINARY.csv` inclui componentes ainda candidatos; não liberar compra/fabricação antes de validação.


### Revisão do conversor regulado da ECU
A revisão Rev C passa a avaliar prioritariamente o LTC3789EGN#PBF em SSOP-28, com laço de limitação média de corrente de saída integrado. Ver `hardware/design/ECU_24V_LTC3789_SSOP28_ENGINEERING_STUDY_REV_C.md`. O estudo LTC3780 SSOP-24 permanece como alternativa secundária. A proteção contra surtos na entrada até o pino VIN é um bloqueio obrigatório antes da montagem/ligação da ECU.

A proteção da entrada foi revisada para a faixa 24–30V e o controlador LTC3789: consultar `hardware/design/INPUT_PROTECTION_LTC3789_LTC4367_REV_B.md`. SMBJ33A não é aprovado como clamp isolado; LTC4367 MSOP-8 com MOSFETs externos é candidato de desconexão por sobretensão/reversão.

### LTC3789 — MOSFETs e loop de corrente
A revisão Rev D documenta critérios de QA–QD, MOSFETs de proteção LTC4367, filtro RF/CF do IOSENSE, limites de corrente e gates de validação: `hardware/design/ECU_24V_LTC3789_MOSFET_AND_CURRENT_LOOP_REV_D.md`. A BOM preliminar inclui RF/CF como candidatos, ainda sem liberação de compra.

### LTC3789 — revisão E de corrente e MOSFETs
Consultar `hardware/design/ECU_24V_LTC3789_CURRENT_LIMIT_AND_MOSFET_REVIEW_REV_E.md` antes de usar as revisões anteriores. A Rev E calcula a faixa de limite com tolerâncias, corrige o balanceamento RF IOSENSE+/- e identifica os MOSFETs da placa de demonstração ADI como SuperSO8/TDSON inadequados à montagem manual pretendida.

### Estágio de potência ECU — revisão F
A arquitetura funcional, o primeiro candidato SO-8 DMT67M8LSS, o estudo de frequência inicial em 200kHz e indutor provisório de 220µH estão documentados em `hardware/design/ECU_POWER_STAGE_ARCHITECTURE_AND_MOSFET_CANDIDATE_REV_F.md`. Componentes continuam candidatos; nenhuma liberação de compra ou fabricação.

### LTC3789 — pinagem e térmica Rev G
A pinagem SSOP-28 GN foi conferida diretamente no datasheet. A Rev G registra a conectividade pino a pino, a topologia A/B/C/D e a pendência térmica do EXTVCC: `hardware/design/LTC3789_SSOP28_PIN_CONNECTIVITY_AND_THERMAL_REV_G.md`. Foi incluída na BOM uma fonte auxiliar regulada de 6,5–8V como estudo para EXTVCC; ainda sem componente selecionado.

### Alimentação auxiliar EXTVCC — revisão H
A fonte auxiliar de 8,072V para o LTC3789 está estudada em `hardware/design/EXTVCC_8V_AUXILIARY_SUPPLY_LMR51606_REV_H.md`. Candidato: LMR51606XFQDBVRQ1, SOT-23-6 gull-wing, sem pad térmico inferior. A BOM inclui indutor e passivos provisórios; o circuito depende de validação térmica, carga EXTVCC, PGOOD e sequência de partida.

### Alimentação lógica 5V/3V3 — revisão I
A revisão `hardware/design/LOGIC_POWER_RAILS_5V_3V3_REV_I.md` substitui os conversores com PowerPAD/THN por candidatos de terminais laterais: LMR50410Y5FQDBVRQ1 (5V) e TLV62568DBVT (3V3). Ambos permanecem candidatos até validação térmica e medição do consumo real do ESP32, TFT, ADC e periféricos. A BOM preliminar foi atualizada; não há liberação de compra ou fabricação.

### Aquisição analógica — revisão J
A arquitetura de aquisição ADS8688 + ESP32 por SPI, com 8 canais multiplexados, alimentação analógica de 5V e I/O de 3,3V, está documentada em `hardware/design/ANALOG_ACQUISITION_ADS8688_ESP32_TFT_REV_J.md`. A rede de entrada permanece aberta até importar a tabela verificada de tensões dos pinos GS1/GS2. O ADC nunca receberá diretamente 24/30V; o divisor 270k/100k está registrado apenas como estudo para canais comprovadamente 0–30V.

### Classificação dos sinais GS1 — revisão K
A revisão `hardware/design/GS1_SIGNAL_CLASSIFICATION_AND_ANALOG_FRONT_END_REV_K.md` cruza o mapeamento GS1 do GS-PRO-1.0 e separa entradas DC, pulsos/frequência, CAN, aterramentos e comandos de solenoides. O divisor 1MΩ/330kΩ é apenas estudo para DC até 30V, considerando a impedância de 1MΩ do ADS8688. CAN e sinais de rotação não serão tratados como entradas ADC genéricas.

### Aquisição exclusivamente estática — revisão L
Escopo confirmado: medir somente níveis de tensão DC nos pinos. Sem frequência/pulsos, decodificação CAN, acionamento de bobinas ou teste de continuidade nesta versão. Arquitetura de varredura sequencial por multiplexadores e ADS8688 documentada em `hardware/design/STATIC_VOLTAGE_ONLY_ACQUISITION_ARCHITECTURE_REV_L.md`. Interfaces CAN e frequência marcadas como não instaladas na BOM.

### Entrada estática e lógica dos multiplexadores — revisão M
A revisão `hardware/design/STATIC_INPUT_CHANNEL_PROTECTION_AND_MUX_LOGIC_REV_M.md` corrige a compatibilidade lógica: multiplexador alimentado em 3,3V é preferível para controle direto pelo ESP32. O divisor 1MΩ/120kΩ é apenas estudo para 0–30V, e proteção fail-safe por pino, inclusive com equipamento desligado e falha de resistor, continua pendente. O CD74HC4067 não está aprovado; fuga pode comprometer precisão.

### Adaptadores universais GS1/GS2 — revisão N
A unidade principal será comum aos dois modelos, com chicotes adaptadores externos intercambiáveis e seleção de perfil na TFT. A revisão `hardware/design/UNIVERSAL_GS1_GS2_ADAPTER_AND_PROFILE_REV_N.md` define identificação elétrica do adaptador, intertravamento contra perfil incorreto e separação dos condutores de alimentação das entradas de medição. O mapeamento GS2 ainda precisa ser localizado/validado; nenhum pino ou valor GS2 será presumido.

### Tabela de referência GS2 e conector comum — atualização
A tabela de 50 posições fornecida pelo usuário foi transcrita em `data/reference/gs2_static_voltage_reference.csv`. A GS1 e GS2 usam o mesmo formato físico de conector, conforme confirmação do usuário; portanto o projeto passa a prever um único conjunto adaptador externo e seleção manual do perfil GS1/GS2 na TFT. A identificação resistiva automática do modelo foi retirada. A equivalência elétrica pino a pino e a correspondência da numeração GS1 A/B com GS2 1–50 ainda precisam ser conferidas antes de liberar o chicote.

### Esclarecimento de hardware GS1/GS2
Conforme confirmação do usuário, os conectores GS1 e GS2 são exatamente iguais; a única diferença entre as versões é o HW do módulo GS. O GS-NEWGEN utilizará um único conector e um único chicote/adaptador para ambas. A seleção GS1 HW/GS2 HW será feita na TFT e carregará a respectiva tabela de tensões. Não haverá identificação resistiva nem adaptadores distintos. A conferência de orientação/numeração entre a documentação antiga GS1 (A/B) e a tabela GS2 (1–50) permanece como validação documental antes do desenho final do chicote.

### Dimensionamento da aquisição — revisão O
A capacidade da placa foi dimensionada para 48 canais sequenciais: três multiplexadores 16:1 e um ADC candidato. A tabela GS2 tem 50 posições, sendo 4 marcadas X, 45 com valores numéricos e 1 oscilante (pino 16), resultando em 46 posições de observação. A tabela GS1 atualmente contém 35 registros mapeados. Os dois perfis usam o mesmo conjunto de conectores/chicote; a seleção GS1 HW/GS2 HW é manual na TFT. Ver `hardware/design/ACQUISITION_CHANNEL_BUDGET_SHARED_GS1_GS2_REV_O.md`. Muxes, divisores e proteções permanecem candidatos até validação de bancada.

### Aquisição analógica — revisão P (vigente)
A revisão `hardware/design/LOW_LEAKAGE_MUX_AND_HIGH_IMPEDANCE_INPUT_REV_P.md` substitui o CD74HC4067 como candidato preferencial pelo ADG706 TSSOP-28, devido à fuga significativamente menor. O divisor foi recalculado para aproximar a impedância de entrada de um multímetro: 2×5,1MΩ em série e 2×470kΩ em paralelo por canal, considerando a entrada de 1MΩ do ADS8688. Três ADG706 oferecem 48 canais sequenciais. Tudo permanece candidato até ensaio de um canal, validação da proteção transitória e conferência de referência de terra. Esta Rev P é a referência vigente para aquisição; não liberar compra, PCB ou conexão à ECU ainda.


### Aquisição — revisão Q (vigente para prototipagem)
A Rev Q substitui a proposta de 3×ADG706 da Rev P: seis multiplexadores ADG1208 8:1 em SOIC-16, três buffers duplos OPA2320AIDR em SOIC-8 e um ADS8688 com seis entradas analógicas usadas. Os seis bancos compartilham A0–A2 e cada banco tem saída independente bufferizada. O divisor de cada pino é 2×5,1MΩ em série e 2×470kΩ em paralelo, com impedância de entrada calculada de aproximadamente 10,435MΩ. O ADC de 1MΩ é isolado do divisor pelo buffer. A Rev Q exige uma nova alimentação regulada de 12V para os ADG1208. Consultar `hardware/design/SIX_BANK_ADG1208_OPA2320_TEST_COUPON_REV_Q.md`. Esta é arquitetura candidata de teste, não esquema liberado. A proteção transitória e o ensaio de um banco continuam bloqueios antes de conectar à GS.

### Ligações elétricas do primeiro banco — revisão Q1
A especificação pino a pino do ADG1208 SOIC-16, OPA2320AIDR SOIC-8 e ADS8688 TSSOP-38, incluindo controle EN ativo alto, endereçamento compartilhado A0–A2, seis saídas independentes, alimentação +12V_MUX e plano do cupom de ensaio, está em `hardware/design/ONE_BANK_PIN_LEVEL_WIRING_AND_TEST_COUPON_REV_Q1.md`. O primeiro protótipo terá apenas um banco de oito entradas; a expansão para 48 canais depende de aprovação nos ensaios de fuga, estabilidade, falhas de resistores, desligamento e backfeed.
