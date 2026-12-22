# GS-NEWGEN — requisitos para seleção do módulo TFT 3,5" SPI

## Requisitos obrigatórios
- Diagonal nominal: 3,5 polegadas.
- Interface: SPI serial de 4 fios (SCLK, MOSI, CS, D/C); MISO opcional para leitura/ID, não obrigatório para renderização.
- Sem touch resistivo ou capacitivo; preferir módulo sem controlador touch para reduzir custo e pinos.
- Controlador documentado, preferencialmente ILI9488, sujeito a confirmação do módulo e validação do driver.
- Resolução nativa desejada: 480 × 320 em landscape (ou 320 × 480 nativa com rotação por software).
- Sinais lógicos compatíveis com 3,3 V. Se módulo exigir 5 V ou tiver level shifter, verificar compatibilidade e frequência SPI.
- Alimentação do painel e backlight claramente especificadas; backlight deve ter resistor/driver apropriado no módulo ou ser comandado por transistor externo.
- Pinout, dimensões mecânicas, posição do conector e MPN/fabricante identificáveis.
- Disponibilidade de datasheet ou documentação suficiente para confirmar controlador, sequência de inicialização e limites elétricos.

## Preferências
- Módulo com conector de borda ou header robusto, fácil de substituir sem dessoldar a placa principal.
- Sem microSD e sem touch para não ocupar pinos e evitar funções não usadas.
- Backlight controlável por PWM via transistor SMD com terminal exposto na PCB principal, caso o módulo permita.
- Boa legibilidade e ângulo de visão para uso em bancada/oficina.
- Frequência SPI comprovada com ESP32; atualizar regiões parciais da tela para não bloquear aquisição.

## Critérios de rejeição
- Anúncio sem identificar o controlador real.
- Módulo que apenas anuncia "SPI" mas usa interface paralela no conector.
- Lógica de 5 V sem compatibilidade documentada com ESP32 3,3 V.
- Corrente do backlight desconhecida.
- Módulo touch incluso não é rejeição elétrica, mas não será conectado nem usado na V1.
- Pinout inconsistente entre anúncio, PCB e documentação.

## Estado do firmware
O PlatformIO atual usa TFT_eSPI com definição ILI9488 e 480 × 320 em landscape como alvo demonstrativo. Essa configuração não comprova que o módulo físico seja compatível. Não congelar GPIOs nem fabricar a PCB até conferir o módulo real.

## Checklist de recebimento do módulo
1. Conferir controlador e resolução.
2. Conferir pinos e tensão lógica com multímetro/documentação.
3. Conferir corrente do backlight.
4. Testar inicialização, cores, orientação e refresh SPI no ESP32.
5. Medir tempo de atualização de uma página de resultados.
6. Executar varredura ADC enquanto a tela atualiza e confirmar que a aquisição não perde o prazo de 2 s.
