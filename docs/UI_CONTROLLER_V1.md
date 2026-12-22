# Controlador de navegação TFT — V1

## Objetivo
Separar a lógica de navegação da biblioteca TFT, para permitir testes nativos antes de adquirir o display.

## Telas
- HOME: estado simples e acesso ao início.
- SCANNING: progresso da varredura; navegação bloqueada.
- RESULTS: snapshot completo, com paginação.
- FAULT: mensagem simplificada.
- INFO: versão do equipamento.

## Botões
- START: somente inicia se o autoteste interno liberar.
- NEXT: avança página somente em RESULTS.
- BACK: retorna à tela inicial ou interrompe fluxo de interface conforme estado.
- INFO: abre informações, exceto durante varredura.

## Segurança de produto
O controlador de interface não acessa diretamente alimentação da ECU nem altera limites de corrente. A aplicação deve manter o bloqueio de diagnóstico até a camada DiagnosticCoordinator autorizar.
Dados simulados devem permanecer claramente identificados e não devem entrar no build de produção.

## Integração pendente
Conectar eventos dos GPIOs e renderização TFT após confirmar o modelo/controlador e a pinagem final do display. A navegação não comprova a operação do circuito de aquisição.
