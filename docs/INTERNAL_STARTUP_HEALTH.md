# Autoteste interno de inicialização — GS-NEWGEN

## Comportamento de produto
O autoteste é interno. O operador não vê etapas, endereços SPI, nomes de ADCs ou códigos técnicos. A interface mostra somente um estado simples: equipamento pronto ou falha que impede diagnóstico.

## Verificações internas
- Inicialização do barramento SPI.
- Resposta/identificação funcional dos sete ADCs, conforme método suportado pelo ADS8688 (não presumir ID se não houver registrador de identificação).
- Configuração dos ADCs e leitura de validação.
- Trilhos monitorados dentro das janelas elétricas definidas.
- Configuração de firmware e mapa de canais coerentes.

## Regra fail-safe
- Diagnóstico bloqueado até todas as verificações obrigatórias passarem.
- Falha de qualquer ADC bloqueia a varredura completa na V1, pois o produto promete 50 canais.
- Saída de alimentação da ECU permanece desligada até autoteste aprovado e comando explícito do fluxo operacional.
- Falha durante aquisição invalida o snapshot completo; não misturar valores novos e antigos sem marcar estado.
- Erros são armazenados internamente para serviço, sem poluir a tela do operador.

## Limites de implementação
O ADS8688 não deve ser tratado como se tivesse necessariamente um identificador de dispositivo único. Usar reset/configuração/readback e teste elétrico de conversão conforme os recursos reais do datasheet. A validação de alimentação requer circuitos de monitoramento próprios; o firmware não consegue inferir trilhos analógicos apenas pelo SPI.

## Testes
Cobrir: todos ADCs OK, um ADC ausente, barramento indisponível, trilho fora da janela e configuração inválida.
