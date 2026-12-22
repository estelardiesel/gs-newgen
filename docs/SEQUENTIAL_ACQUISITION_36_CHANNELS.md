# Estratégia de aquisição sequencial — 36 canais

## Decisão confirmada
O GS-NEWGEN fará varredura automática sequencial: um canal por vez, em ciclo contínuo durante a etapa de aquisição. Os 36 pontos físicos permanecem individualizados eletricamente; não serão unidos entre si. A leitura não precisa ser simultânea.

## Valores de referência de bancada
O responsável pelo projeto confirmou que os valores registrados no mapeamento GS1, inclusive os pontos de comunicação A1/CAN-H e A4/CAN-L, foram medidos em bancada por ele. Preservar esses valores como referências observadas na condição de ensaio registrada. Eles não devem ser substituídos por valores genéricos de CAN veicular.

## Arquitetura candidata
- Cinco ADCs multiplexados de oito canais (por exemplo, ADS8688) podem atender 36 entradas, deixando quatro posições de reserva.
- Todos os ADCs podem compartilhar o barramento SPI, cada um com seu próprio chip-select, se a integridade de sinal e o driver forem validados.
- Alternativamente, avaliar menos ADCs com multiplexadores externos; somente escolher após comparar custo, impedância, fuga, proteção, settling e crosstalk.
- Cada canal deve manter seu próprio front-end de proteção/atenuação e identificação física.
- Alimentação da ECU, retornos de terra e sinais de comunicação precisam de classificação elétrica própria; não presumir que todo ponto seja uma entrada genérica de alta impedância.

## Temporização de varredura
A frequência final não está definida. Para cada mudança de canal:
1. Selecionar o canal.
2. Aguardar tempo de acomodação do multiplexador/front-end/ADC.
3. Fazer uma ou mais conversões de descarte, se ensaios demonstrarem necessidade.
4. Amostrar e aplicar calibração individual.
5. Registrar timestamp e qualidade da amostra.
6. Avançar para o próximo canal.

Definir tempo de acomodação e frequência de atualização por ensaio com fonte de bancada e multímetro de referência. Não prometer simultaneidade nem frequência antes de medir.

## Diagnóstico
- Uma amostra isolada não basta para classificar falha: usar janela de estabilidade/filtro e critérios definidos por canal.
- Comparar com limites min/max validados para a mesma condição de bancada.
- Distinguir: dentro da faixa, fora da faixa, instável, sem leitura, ADC/comunicação com erro e limite ainda não validado.
- A interface deve mostrar a hora/ordem da leitura e pode indicar que os canais são varridos sequencialmente.

## Segurança
A varredura de software não substitui proteção individual de entrada, limitação de corrente e corte de alimentação em hardware. Primeiro validar cada front-end isoladamente, depois o conjunto com fonte limitada e cargas de teste; só então conectar ECU.
