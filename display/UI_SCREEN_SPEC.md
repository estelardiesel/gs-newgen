# Interface TFT — GS-NEWGEN

## Tela 1 — Inicialização
- Logotipo/nome GS-NEWGEN.
- Versão de firmware.
- Autoteste do display, ADCs, memória e sensores de alimentação.
- Não habilitar saída de alimentação ECU se autoteste crítico falhar.

## Tela 2 — Pronto para testar
- Estado: PRONTO.
- Tensão de entrada do equipamento.
- Estado da alimentação 24 V da ECU.
- Corrente da ECU.
- Botão físico INICIAR.

## Tela 3 — Diagnóstico em andamento
- Progresso 0–50.
- Canal atual em destaque (ex.: 17 ou CH).
- Valor de tensão DC com duas casas decimais, conforme resolução/precisão validada.
- Grade resumida dos demais canais.
- Botão físico PARAR.

## Tela 4 — Resultado
- Resumo de leituras.
- Total de leituras dentro de limites validados.
- Total fora de limites validados.
- Total de canais sem limites validados.
- Falhas de aquisição/ADC.
- Data/hora apenas se relógio confiável disponível; caso contrário usar contador de sessão.

## Tela 5 — Detalhes
- Duas páginas de 25 canais:
  - Página A: pinos 01–25.
  - Página B: pinos 26–46, CH, CL, A, B.
- Mostrar valor medido, referência, limites min/max e status de validação.
- Não inventar limites.

## Máquina de estados
BOOT -> SELF_TEST -> READY -> SCANNING -> RESULTS.
De qualquer estado operacional: STOP_REQUEST -> SAFE_STOP -> READY.
Erro crítico de alimentação ou ADC: FAULT -> desabilitar alimentação da ECU por hardware e software, exibir código de erro.

## Botões sem touch
- BTN_START: inicia/reinicia sequência automática.
- BTN_STOP: interrompe varredura e solicita estado seguro.
- BTN_PREV: página anterior nas telas de resultado/detalhes.
- BTN_NEXT: próxima página nas telas de resultado/detalhes.

## Regras
- Botões devem ter debounce.
- Pressão longa em STOP deve ter função de parada segura, se necessário.
- Não iniciar automaticamente a alimentação da ECU após reinicialização.
- O estado de saída deve ser desligado por padrão após reset/boot.
- A UI nunca deve substituir proteções de hardware.
