# Referência de pinos externos GS1 — importada para GS-NEWGEN

Origem: https://github.com/estelardiesel/GS-PRO-1.0/blob/main/docs/mapeamento-pinos-externos-gs1.csv

## Uso e limites
- Preserva conectores externos A/B, pinos externos, pinos internos GS, tensões de referência e funções documentadas.
- É uma referência para a variante/documentação de origem; não é automaticamente universal para todas as variantes GS.
- Tensões de referência não são limites min/max de aprovação.
- Alimentações, terras, comandos de solenoides, CAN-H/CAN-L e sinais de sensores permanecem identificados por classe. Não ligar indiscriminadamente todos os pinos a entradas ADC sem revisão de segurança.
- O projeto GS-NEWGEN prevê pontos adicionais (CAN-H/L e A/B separados conforme requisito anterior). A contagem final de 50 pontos precisa ser reconciliada com o mapeamento físico completo antes de fabricar.
- Não alterar pinagem/classificação sem comparar com documentação e medições de bancada do módulo específico.

## Próximo uso
Associar apenas pontos aprovados a ADC/canal, preservando conector, pino externo, pino interno GS, classe de sinal, referência medida, limites min/max validados, faixa ADC e proteção.
