# Ecossistema de desenvolvimento — GS-NEWGEN

## Ferramentas recomendadas

### KiCad
Uso: esquemático, PCB, bibliotecas, ERC/DRC e Gerber.
Site: https://www.kicad.org/
Usar como fonte única dos arquivos eletrônicos em hardware/kicad/.

### ngspice
Uso: simulação DC, transiente, AC, ruído e variações de componentes.
Site: https://ngspice.sourceforge.io/
Manter netlists em simulation/analog_frontend/ e registrar hipóteses/resultados.

### Wokwi
Uso: prototipar lógica do ESP32, estados, botões, temporização e UI mock.
Site: https://wokwi.com/
Limite: não substitui simulação SPICE do front-end analógico, nem valida proteção elétrica, tolerâncias ou interação com ECU.

### PlatformIO
Uso: build, dependências, upload e testes de firmware.
Site: https://platformio.org/

### LVGL
Uso: interface embarcada na TFT.
Site: https://lvgl.io/

## Repositórios públicos de referência (não copiar sem revisão de licença e hardware)

1. drmcnelson/Laboratory-Instrumentation-Amplifier-with-16bit-1MSPS-ADC
https://github.com/drmcnelson/Laboratory-Instrumentation-Amplifier-with-16bit-1MSPS-ADC
Interesse: reúne KiCad, firmware para aquisição com ADC de 16 bits, utilitários Python e modelos SPICE. É o exemplo mais próximo do fluxo de instrumentação de bancada. Hardware usa outra plataforma/ADC; aproveitar arquitetura, documentação e metodologia, não copiar o circuito sem recalcular.

2. RileyCornelius/Esp32-Box-Lvgl-Example
https://github.com/RileyCornelius/Esp32-Box-Lvgl-Example
Interesse: PlatformIO, ESP32, Arduino, LVGL e TFT_eSPI. Serve como referência de organização e interface. A placa/display do exemplo não é a nossa, portanto adaptar apenas estrutura e drivers após confirmar controlador/resolução/pinos do display escolhido.

3. lvgl/lv_platformio
https://github.com/lvgl/lv_platformio
Interesse: projeto de exemplo LVGL organizado para PlatformIO. Útil como base de configuração e testes de UI.

## Agentes e automação

Não há, neste momento, um plugin especializado em engenharia eletrônica/KiCad/ECU instalado neste ambiente. O conector GitHub já conectado permite ler e gravar os arquivos do repositório privado. Agentes de código externos podem auxiliar em tarefas de firmware e testes, mas alterações em esquemáticos, BOM, proteção e limites de diagnóstico precisam de revisão de engenharia.

Sugestão de automações no próprio GitHub:
- CI para compilar firmware PlatformIO em cada pull request.
- Testes unitários do ScanScheduler e do DiagnosticEngine.
- Verificação de formatação e análise estática do C++.
- Validação de CSV/JSON do mapa de 50 entradas.
- Artefatos de build anexados ao workflow, sem publicar firmware automaticamente em hardware.

## Política para dependências e código externo
- Registrar URL, licença, versão/commit e arquivos aproveitados.
- Preferir dependências oficiais e versões fixadas.
- Não importar código sem verificar licença.
- Não incorporar valores de referência de outros projetos como limites da GS.
- Não aceitar geração automática de esquemático/BOM sem revisão.
- Manter simulação, firmware e PCB versionados juntos, com resultados de teste.

## Próximas ações recomendadas
1. Confirmar modelo exato do ADC e display antes de selecionar drivers.
2. Obter datasheet do módulo TFT 3,5" e identificar controlador, interface, touch e tensão lógica.
3. Escolher ADC após comparar ADS8688 com alternativas; não comprar sete unidades ainda.
4. Criar CI de compilação PlatformIO e testes unitários.
5. Desenvolver e simular um canal completo antes de replicar 50 vezes.
