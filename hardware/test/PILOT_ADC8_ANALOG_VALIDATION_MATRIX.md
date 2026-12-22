# PILOT-ADC8 — matriz de verificação do front-end e aquisição

| Ensaio | Entrada aplicada | Resultado esperado | Evidência a registrar |
|---|---|---|---|
| Zero | 0 V | Offset dentro do limite a definir | Código bruto, tensão, temperatura |
| Baixo | 1 V | Leitura linear e estável | Erro absoluto e repetibilidade |
| Baixo-médio | 3 V | Leitura linear e estável | Erro absoluto e repetibilidade |
| Médio | 5 V | Leitura linear e estável | Erro absoluto e repetibilidade |
| Médio-alto | 12 V | Sem saturação | Erro e corrente de entrada |
| Alto | 24 V | Sem saturação | Erro, ripple e corrente |
| Máximo contínuo | 28 V | Headroom preservado | Erro e temperatura |
| Repetibilidade | 1000 varreduras de 8 canais | Sem troca/duplicação de canais | Log de timestamps e códigos |
| Falha de ADC | Desconectar SPI/RESET | Grupo marcado indisponível | Código de falha e tempo de detecção |
| TFT ativa | Atualização parcial simultânea | Varredura dentro da meta global | Tempo de scan e frames perdidos |

## Regras
- Não usar a tolerância de 0,1 V da tela como especificação de exatidão.
- Definir limites de aprovação antes de declarar os canais OK.
- Nunca apresentar dados antigos como medições atuais.
- Não conectar a GS real até que proteção, divisor, retorno e corrente de entrada sejam aprovados.
- Registrar versão de hardware, firmware, calibração, instrumentos e condições ambientais.

Status: plano de verificação preliminar; critérios numéricos de exatidão ainda pendentes.
