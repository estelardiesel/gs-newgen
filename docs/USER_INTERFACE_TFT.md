# Interface TFT 3,5" — especificação funcional V1

## Hardware-alvo
- ESP32-WROOM-32.
- TFT 3,5" 480×320 em landscape como alvo de projeto; controlador exato ainda deve ser confirmado pela compra do display.
- Sem touch.
- Navegação por botões físicos.
- Biblioteca atual no protótipo: TFT_eSPI, controlador ILI9488 configurado provisoriamente.

## Regras de produto
- Autoteste interno e silencioso. Não mostrar nomes dos ADCs, registradores SPI ou sequência de testes.
- Operador vê apenas "PRONTO", "EM DIAGNÓSTICO" ou "FALHA — procure assistência".
- Não mostrar dados fictícios em modo de operação. Dados sintéticos só em build de demonstração, com rótulo persistente "SIMULAÇÃO".
- Mostrar 50 entradas: pinos 01–46, CH, CL, A e B.
- Exibir tensão com uma casa decimal; guardar precisão integral no modelo.
- Não classificar OK/FAIL sem tabela validada de limites por pino. Na V1, apresentar leitura e estado de aquisição, não aprovação elétrica especulativa.
- Snapshot incompleto, expirado ou inválido nunca é exibido como leitura atual.

## Navegação por botões
- TESTE/INICIAR: iniciar diagnóstico quando estado READY.
- PRÓXIMO: percorrer páginas/listas de canais.
- VOLTAR: retornar à tela inicial.
- INFO: versão do firmware e identificação do equipamento.
- Nenhuma ação do operador pode alterar o limite interno de corrente.

## Telas
1. Inicial: estado simples, conexão/saída ECU e botão iniciar.
2. Diagnóstico em andamento: progresso e indicação de atividade, sem telemetria interna.
3. Resultado: tabela paginada com 50 canais, tensão (0,1 V), estado válido/indisponível.
4. Falha: mensagem curta e orientação para assistência; detalhes somente em log técnico de serviço.
5. Informações: versão hardware/firmware.

## Paginação
Recomendação: 8 a 10 linhas por página, com navegação física; 50 entradas distribuídas em páginas, sem fonte pequena. Destacar CH, CL, A e B como grupo separado dos pinos 01–46.

## Pendências
- Confirmar controlador, resolução e pinagem do módulo TFT comprado.
- Definir botões e GPIO sem conflitos com SPI/CS dos sete ADS8688.
- Implementar telas ligadas a dados reais somente após validação elétrica.
- Testar legibilidade, contraste e resposta dos botões.
