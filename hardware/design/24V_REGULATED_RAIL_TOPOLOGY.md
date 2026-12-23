# Arquitetura de potência — decisão de topologia

## Requisitos
- Jack de entrada: 24–30 V DC.
- ECU deve receber 24 V regulados em toda a faixa de entrada.
- Corrente observada na ECU: cerca de 140 mA; não é corrente máxima garantida.
- Limite de corrente interno fixo e corte independente do ESP32.
- Sete ADS8688, ESP32-WROOM-32 e TFT 3,5" sem touch.

## Correção importante
Um conversor buck simples não regula 24 V de saída quando sua entrada está exatamente em 24 V, pois necessita de margem de tensão (dropout). Para manter 24 V regulados com Jack variando de 24 a 30 V, o ramo da ECU precisa de um conversor buck-boost (ou topologia equivalente com capacidade de elevar e reduzir). Não usar o Jack diretamente na ECU, pois a entrada pode chegar a 30 V.

## Bloco proposto
Jack 24–30 V -> proteção de entrada -> barramento protegido -> conversor buck-boost 24 V -> eFuse TPS2662x (candidato) -> conector do chicote GS.

Ramos auxiliares separados:
- 5 V regulados/filtrados para AVDD dos ADS8688.
- 3,3 V para ESP32 e lógica; DVDD dos ADCs conforme datasheet.
- TFT alimentada conforme especificação do módulo que será selecionado.

## Consequências de projeto
- O buck-boost precisa operar continuamente em 24–30 V de entrada e regular 24 V na saída, inclusive no limite inferior.
- Como entrada e saída podem ser quase iguais em 24 V, selecionar controlador/topologia cuja faixa de operação inclua essa condição sem dropout.
- Dimensionar corrente de saída para carga observada de 140 mA, mais margem de projeto determinada após medir inrush e variação de módulos.
- Calcular eficiência, dissipação, corrente de entrada máxima, indutor, MOSFETs, capacitores e layout.
- O eFuse fica após o trilho regulado de 24 V para proteger o chicote/ECU. Confirmar estabilidade/compatibilidade dinâmica entre buck-boost e eFuse.
- O limite de corrente permanece fixo por componentes, sem potenciômetro externo; o valor final só após caracterização da carga.
- Testar a fonte com carga eletrônica em 24 V de entrada e em 30 V de entrada, antes de conectar uma ECU.

## Trilhos auxiliares
Não selecionar reguladores finais até levantar o consumo máximo dos sete ADS8688, ESP32, TFT/backlight e periféricos. Usar desacoplamento e referência analógica conforme documentação TI.

## Estado
A topologia buck-boost para o ramo ECU é uma exigência arquitetural. Nenhum conversor específico, BOM ou PCB foi aprovado ainda.


## Registro detalhado da arquitetura
Consultar `ECU_24V_BUCK_BOOST_ARCHITECTURE_REV_A.md` para a arquitetura corrigida, requisitos, avaliação de controlador em SSOP-24, proteção eletrônica de saída e plano de validação. A alimentação 24V_ECU_REG é um ramo independente dos rails 5 V e 3,3 V.
