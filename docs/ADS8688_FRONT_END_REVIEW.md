# Revisão técnica — implicações do ADS8688 e do front-end 0–28 V

## Encapsulamento
O ADS8688IDBT é fornecido em TSSOP-38 (DBT), com terminais gull-wing expostos e pitch de 0,5 mm. É compatível com montagem manual cuidadosa com fluxo, ponta adequada e inspeção ampliada; não é BGA nem pacote de terminais ocultos.

## Faixa de entrada
O ADS8688 oferece ranges programáveis até ±10,24 V. O datasheet especifica proteção de entrada até ±20 V, mas isso não autoriza aplicação contínua de 28 V diretamente no pino. O sistema exige atenuação/condicionamento externo para 0–28 V e proteção contra transientes adequada ao ambiente automotivo.

## Arquitetura de canais
O ADS8688 possui oito canais com multiplexação interna e conversão sequencial. A especificação de 50 canais deve ser entendida como 50 entradas físicas independentes medidas em sequência, não 50 conversões simultâneas.

## Primeiro protótipo
Recomendação: placa piloto com um ADS8688 e oito entradas. Validar um canal e depois os oito; só então replicar sete blocos na placa completa.

## Fontes primárias
- Texas Instruments, ADS868x datasheet, Rev. C: https://www.ti.com/lit/ds/symlink/ads8688.pdf
- Página oficial ADS8688 / ADS8688IDBT: https://www.ti.com/product/ADS8688/part-details/ADS8688IDBT

Este documento é revisão de arquitetura. Não substitui cálculo do front-end, revisão esquemática, simulação e ensaios físicos.
