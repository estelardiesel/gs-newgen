# Árvore de alimentação V1 — revisão após decisão de entrada 24–30 V

## Decisão confirmada
- Entrada externa por Jack DC: **24 a 30 V DC**.
- Não projetar operação abaixo de 24 V na V1.
- Saída para alimentação da ECU GS: **24 V regulados**, não acompanhar a tensão bruta do Jack.
- Consumo observado da ECU em bancada: aproximadamente 140 mA. É observação, não limite máximo garantido.
- ESP32-WROOM-32; sete ADS8688; TFT 3,5" sem touch, modelo exato pendente.

## Arquitetura de energia
1. Jack 24–30 V.
2. Proteção de entrada: inversão, fusível/elemento de sobrecorrente, transientes e filtragem dimensionados para fonte de bancada e ambiente previsto.
3. Barramento protegido 24–30 V.
4. Ramo ECU: conversor buck regulado para 24 V, com limitação de corrente ajustável e corte físico independente do ESP32. Não conectar Jack diretamente à ECU.
5. Ramo analógico: conversor para 5 V de baixo ruído para AVDD dos ADS8688, com filtragem/desacoplamento local.
6. Ramo digital: conversor/regulador para 3,3 V, dimensionado para ESP32, lógica e DVDD dos ADCs conforme datasheet.
7. TFT: alimentar conforme módulo exato e consumo de backlight; não presumir tensão antes da seleção.

## Por que regular 24 V para a ECU
A fonte externa varia de 24 a 30 V, enquanto a ECU deve receber 24 V regulados. Um buck simples não consegue manter 24 V regulados quando a entrada está exatamente em 24 V, pois precisa de margem de dropout. Para cumprir literalmente 24–30 V de entrada e 24 V regulados na saída, selecionar conversor buck-boost com faixa e corrente adequadas. Alternativamente, seria necessário elevar a tensão mínima do Jack, mas essa não é a decisão atual.

## Estimativa de potência — referência, não dimensionamento final
- 24 V × 0,14 A = 3,36 W para a carga observada.
- 0,20 A pode ser usado somente como cenário preliminar: 24 V × 0,20 A = 4,8 W.
- 0,20 A não está aprovado como limite de corrente. Medir partida/inrush, variação entre módulos e falhas antes de definir limite.
- Somar potência dos sete ADCs, ESP32, TFT e perdas para dimensionar fonte externa, conectores, trilhas e térmica.

## Proteção e controle
- Limitação de corrente do ramo ECU com ajuste interno fixo por componentes (resistores/configuração de fábrica), sem potenciômetro acessível ao operador; implementar em hardware, não apenas software.
- ESP32 monitora corrente, mas corte continua funcional se firmware travar.
- Saída ECU desligada por padrão durante boot/reset e após falha.
- STOP solicita desligamento; proteção de hardware tem prioridade.
- Fusível de entrada não substitui proteção individual dos canais de medição.
- Documentar polaridade e pinagem do Jack.

## Requisitos ADS8688
- AVDD 5 V conforme datasheet.
- DVDD dentro da faixa permitida e compatível com SPI do ESP32; 3,3 V é opção preliminar sujeita à revisão do datasheet.
- Desacoplamento por pino/dispositivo e roteamento conforme datasheet TI.
- Não alimentar sete ADCs pelo regulador 3V3 da placa ESP32.
- Calcular consumo total usando máximos do datasheet e margem térmica antes de selecionar conversores.

## Pendências antes de BOM/esquemático final
1. Definir limite de corrente ECU após medir inrush e variação.
2. Definir monitoramento e corte de corrente.
3. Selecionar buck-boost 24 V, buck 5 V e regulador/conversor 3,3 V com faixa de entrada 24–30 V e análise térmica.
4. Confirmar consumo TFT/backlight.
5. Confirmar consumo ADS8688 × 7 e referência.
6. Desenhar proteção de entrada e desacoplamento.
7. Testar fonte com carga eletrônica, primeiro sem ECU.
8. Validar saída 24 V com entrada de 24 V e 30 V antes de conectar ECU.

## Estado
Requisito de entrada 24–30 V e saída ECU 24 V regulados está definido. Corrente limite, componentes, esquema e PCB ainda não foram liberados para fabricação.
