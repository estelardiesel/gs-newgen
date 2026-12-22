# Modelo de apresentação dos canais

Este módulo converte um snapshot completo em linhas prontas para a TFT, sem dependência da biblioteca gráfica.

- Índices 0–45 são apresentados como PINO 01–PINO 46.
- Índices 46–49 são CH, CL, A e B.
- Snapshot incompleto/inválido ou canal não lido resulta em "--.- V".
- Sem calibração aprovada por canal, não apresenta número como medição válida.
- Valores calculados fora de 0–28 V são identificados como fora da faixa de apresentação, não como defeito da ECU.
- O arredondamento para 0,1 V ocorre apenas na camada de apresentação.

Nota: o fator de escala atual do ADS8688 e do divisor ainda é preliminar. Este modelo só deve ser ligado a leituras reais após confirmar configuração de range, transferência digital, front-end e calibração em bancada.
