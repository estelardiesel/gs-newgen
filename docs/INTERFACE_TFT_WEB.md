# Interface do GS-NEWGEN — TFT e interface web

## Decisão de arquitetura
A interface principal da TFT 3,5 polegadas será nativa no ESP32, em C++ usando LVGL (ou TFT_eSPI para protótipo inicial). Uma página HTML não é renderizada diretamente na TFT como em um navegador: o ESP32 não possui navegador/ambiente Chromium para isso.

## TFT local
- HOME: perfil do módulo, estado da alimentação e prontidão.
- TEST: progresso do diagnóstico e tabela paginada de tensões.
- FAULT: somente canais divergentes, com valor medido e limite validado.
- DETAILS: referência, faixa, unidade e estado de calibração do canal.
- VERSION: versão do firmware, hardware e perfil.
- Layout adaptado a 480x320, com botões físicos TEST, FAULT e VERSION.

## Interface web complementar (opcional)
O ESP32 poderá hospedar uma interface web local via Wi-Fi, servida a celular ou computador. Ela não será exibida diretamente na TFT. Usos possíveis:
- acompanhar resultados em tela maior;
- configurar perfis autorizados;
- exportar relatórios CSV/PDF via computador/celular;
- consultar histórico e logs;
- atualizar firmware em uma etapa posterior, com controles de segurança.

## Separação de responsabilidades
O motor de diagnóstico será independente da TFT e da interface web. Ambos recebem os mesmos dados estruturados de medição e estado. A lógica de aprovação/reprovação nunca ficará dentro do HTML ou dos componentes visuais.

## Comunicação interna
Criar uma camada de serviço que exponha snapshots de diagnóstico e eventos. A UI local consome os dados diretamente; a interface web consome os mesmos dados via endpoints HTTP/JSON ou WebSocket, se necessário.

## Segurança e operação
- A interface web não poderá habilitar a alimentação da ECU nem alterar limites de proteção críticos na V1.
- Wi-Fi desativado por padrão durante testes elétricos, salvo quando explicitamente necessário.
- Não expor servidor à internet; acesso apenas na rede local/AP do equipamento, com autenticação se houver configurações.
- Falha de Wi-Fi não pode interromper aquisição, proteção ou diagnóstico local.
- O corte de sobrecorrente deve ser hardware independente.

## Recomendação
Começar com TFT local em C++/LVGL. Depois que aquisição e diagnóstico estiverem estáveis, adicionar interface web complementar para relatórios e acompanhamento remoto local. Para protótipo muito inicial, TFT_eSPI pode permanecer enquanto validamos a tela; LVGL é melhor para uma UI mais rica e escalável.
