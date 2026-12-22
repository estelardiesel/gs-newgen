# GS-NEWGEN — modo de operação totalmente off-line (Rev A)

## Decisão funcional
A primeira versão do GS-NEWGEN operará totalmente off-line:
- Wi-Fi desabilitado no firmware.
- Bluetooth/BLE desabilitado no firmware.
- Nenhuma conexão à nuvem ou dependência de rede para inicialização, medição ou apresentação.
- Interface, aquisição, processamento, alarmes e histórico temporário executados localmente.
- TFT 3,5" sem touch como interface principal; navegação por botões físicos/encoder conforme desenho mecânico futuro.

## Implicações para firmware
1. Não inicializar stacks Wi-Fi/Bluetooth.
2. Desabilitar políticas de reconexão e serviços de rede.
3. Priorizar tarefas locais: varredura ADC, filtragem, validação de faixa, atualização de tela e diagnóstico.
4. Manter temporização determinística da varredura e evitar que a atualização gráfica bloqueie a aquisição.
5. Implementar watchdog e tratamento de falha de ADC/alimentação.
6. Configurar estados de inicialização seguros para CS, RESET e seleção de ADC.
7. Se houver armazenamento local, definir o suporte físico (flash interna, microSD ou FRAM) separadamente; não presumir persistência sem hardware.

## Implicações para alimentação
- Não dimensionar o projeto para transmissão RF ativa na versão inicial.
- Isso não elimina picos de corrente do ESP32 durante processamento, inicialização e periféricos.
- Manter a recomendação de fonte de 3,3 V com capacidade adequada e margem transitória; confirmar corrente com a configuração de firmware e periféricos real.
- A TFT/backlight permanece carga separada e depende do módulo escolhido.
- Não reduzir a fonte para 3,3 V com base apenas na desativação do rádio.

## Preparação para futuro
A capacidade Wi-Fi/Bluetooth do módulo pode permanecer fisicamente disponível para uma futura revisão, mas deve ficar desativada por padrão e não fazer parte dos requisitos de funcionamento da versão 1.0. Não adicionar antena, conectividade ou componentes de rede externos nesta fase.

## Critérios de aceitação
- O equipamento inicia e opera sem SIM, rede, roteador, internet ou smartphone.
- Todas as funções essenciais de leitura e apresentação funcionam offline.
- A varredura de todos os canais não sofre bloqueio por tarefas de interface.
- A interface local permite selecionar teste, visualizar canais e identificar falhas.
