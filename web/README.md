# GS-NEWGEN Web Companion
Interface complementar acessada por celular/computador na rede local do equipamento. Não será executada diretamente na TFT.

## Objetivos
- Estado do testador e tabela dos 36 canais.
- Consulta de resultados do teste atual.
- Exportação CSV; PDF pelo computador em etapa posterior.
- Sem controles para habilitar alimentação da ECU ou alterar limites críticos na V1.

## Rede
- ESP32 poderá operar como ponto de acesso local dedicado ou conectar-se a uma rede local.
- Servidor não deve ser exposto à internet.
- Wi-Fi é opcional e não pode bloquear aquisição nem proteção.
- TFT e web consomem o mesmo DiagnosticSnapshot.
- Endpoints planejados: GET /api/status e GET /api/measurements.

## Segurança
- Sem endpoint web para acionar linhas 30/15 na V1.
- Sem credenciais fixas no código.
- Wi-Fi desativado por padrão durante ensaios elétricos.
