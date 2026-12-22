# PILOT-ADC8 — plano de integração do ADS8688 em modo standalone (Rev A)

## Fonte oficial
Texas Instruments, ADS8684/ADS8688 datasheet SBAS582C, seções 7.6 e 8.4:
https://www.ti.com/lit/ds/symlink/ads8688.pdf

## Decisão da placa piloto
A PILOT-ADC8 usa um único ADS8688 em modo standalone. Portanto:
- CS do ADS8688 piloto será controlado diretamente por um GPIO dedicado do ESP32; não instalar 74HC138 na placa piloto.
- DAISY (pino 3) deve ser conectado a GND para operação standalone, conforme TI.
- SDO (pino 36) vai ao MISO dedicado do SPI de aquisição.
- SDI (pino 1) recebe MOSI.
- SCLK (pino 37) recebe clock.
- CS (pino 38) é ativo baixo.
- RST/PD (pino 2) deve ter estado de power-up definido e ser comandado pelo MCU ou por reset supervisor; confirmar duração e sequência no datasheet.
- REFSEL (pino 4) será configurado conforme a decisão de usar referência interna; a escolha deve seguir as condições do datasheet e a rede REFCAP/REFIO completa.

## Protocolo de conversão — requisito crítico
O ADS8688 usa pipeline de seleção/conversão:
1. O canal a converter em um frame é selecionado no frame anterior.
2. A borda de descida de CS inicia a amostragem/conversão do canal já selecionado.
3. Durante o frame atual, o MCU transfere os dados da conversão e envia a configuração/canal para o próximo frame.
4. O resultado lido no frame atual corresponde à amostra anterior, não automaticamente à seleção recém-enviada.
5. CS alto coloca SDO em alta impedância após o tempo especificado; o datasheet especifica t_DZ_CSDO máximo de 10 ns.
6. Respeitar t_ACQ mínimo de 1150 ns, t_CONV máximo de 850 ns, t_PH_CS mínimo de 30 ns, t_SU_CSCK mínimo de 30 ns e clock máximo de 17 MHz, aplicando margens de firmware/layout.

O driver deve separar explicitamente a seleção do próximo canal da leitura da conversão anterior, por meio de máquina de estados. Não mascarar o pipeline com uma API que sugira conversão instantânea do canal selecionado no mesmo frame.

## Compartilhamento futuro do MISO (sete ADCs)
A TI especifica SDO em alta impedância quando CS está alto. Isso torna possível estudar um MISO compartilhado entre os sete dispositivos, desde que:
- cada ADC tenha CS individual e somente um CS ativo por vez;
- haja tempo de guarda após CS subir antes de selecionar outro ADC;
- o decoder 74HC138 seja desabilitado enquanto muda os endereços;
- não haja glitch de CS durante reset/boot;
- o comportamento seja confirmado com analisador lógico/osciloscópio na placa de sete ADCs.
Na placa piloto de um ADC, não há necessidade de decoder nem de validação de contenção entre ADCs.

## Clock e temporização inicial
O datasheet especifica fSCLK máximo de 17 MHz. Começar a validação de bancada com clock conservador (por exemplo 1 MHz) e subir gradualmente após verificar forma de onda, setup/hold e integridade. 1 MHz é apenas ponto inicial de bring-up, não parâmetro final obrigatório.

## Atribuição de canal
- ADS8688 contém oito canais AIN0…AIN7.
- Mapear os oito conectores piloto aos canais físicos com tabela versionada.
- Fazer conversão de descarte/flush após reset ou alteração de faixa/configuração se a análise do pipeline indicar que a primeira amostra não é válida.
- Guardar código bruto, canal que realmente produziu a amostra, faixa configurada e timestamp.

## Plano de ensaio
1. Sem front-end conectado, validar rails, reset e estado idle.
2. Validar comunicação SPI e leitura de registradores/modos conforme protocolo TI.
3. Aplicar fonte de bancada diretamente apenas ao front-end já calculado e protegido; nunca exceder limites absolutos dos pinos ADC.
4. Verificar a associação canal/amostra usando oito níveis DC distintos.
5. Verificar a sequência com analisador lógico: CS, SCLK, SDI, SDO.
6. Confirmar latência de pipeline e nenhuma troca de canal incorreta.
7. Fazer 1000 varreduras de oito canais e registrar tempo, erros e repetibilidade.
8. Só depois testar com sinais GS reais em procedimento controlado.

## Observação de desempenho
O ADS8688 especifica até 500 kSPS, clock serial até 17 MHz e tempo de aquisição mínimo de 1,15 µs. A meta do instrumento (50 pontos em <=2 s) é modesta em relação à taxa nominal, mas precisa ser comprovada incluindo front-end, multiplexação, firmware, atualização TFT e validação de dados.

## Estado
Plano de integração do piloto. Não constitui autorização para conectar a GS real nem liberação de PCB; front-end 0–28 V, fonte e pinagem precisam estar aprovados separadamente.
