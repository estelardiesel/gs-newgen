# Decisão de linguagem — firmware GS-NEWGEN

## Recomendação
Usar C++ no ESP32-WROOM-32, inicialmente com Arduino framework dentro do PlatformIO. Manter o projeto estruturado para uma possível migração controlada para ESP-IDF se os requisitos de robustez, watchdog, tarefas e diagnóstico exigirem.

## Por que C++
- Execução nativa no ESP32, sem interpretador.
- Bom desempenho e previsibilidade para aquisição SPI, temporização e controle de estados.
- Ecossistema maduro para ESP32, TFT, ADCs, I2C, SPI, GPIO e watchdog.
- Integração direta com PlatformIO e bibliotecas existentes.
- Permite compartilhar drivers e módulos com ESP-IDF posteriormente, se escritos com interfaces limpas.

## Por que não MicroPython na V1
MicroPython é excelente para protótipos e automação simples, mas não é a primeira escolha para um instrumento de bancada que precisa de aquisição repetível, temporização previsível, controle de alimentação e tratamento rigoroso de falhas. Pode ser usado em protótipos auxiliares, mas não será o firmware principal.

## Onde Python pode ser útil
Python pode ser usado no computador para ferramentas de calibração e produção, análise de logs, comparação de medições, geração de relatórios, testes automatizados via serial, conversão/validação de CSV de pinagem e scripts para BOM/documentação.

## Arquitetura proposta do firmware C++
- app/: máquina de estados e coordenação do diagnóstico;
- drivers/: TFT, ADC, monitor de corrente e GPIO;
- measurement/: conversão ADC para volts, filtros, calibração e validação;
- power/: sequência de alimentação, intertravamentos e falhas;
- profiles/: mapas de pinos e parâmetros GS1/GS2/EPS3;
- ui/: telas e navegação;
- storage/: configuração e histórico, quando definidos;
- diagnostics/: classificação de resultados e registro de falhas.

## Regras de segurança de software
- O firmware não será a única proteção contra sobrecorrente; o corte primário deve ser hardware.
- Estado seguro por padrão: saídas de alimentação desativadas durante boot, reset ou falha.
- Watchdog e detecção de falhas de ADC/comunicação.
- Nenhum resultado será marcado OK sem limites min/max validados por pino.
- Valores demonstrativos devem ficar isolados do código de aquisição real e nunca ser confundidos com leituras de ECU.

## Plano
1. Continuar V1 em C++/Arduino + PlatformIO para acelerar interface e prototipagem.
2. Implementar drivers e lógica em módulos independentes, sem lógica de diagnóstico dentro da tela.
3. Testar aquisição com fonte DC e instrumentos de referência.
4. Avaliar ESP-IDF quando a arquitetura de hardware estiver estável ou se for necessário maior controle sobre tarefas e segurança.
