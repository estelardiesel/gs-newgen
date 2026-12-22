# Coordenação do diagnóstico — V1

A camada DiagnosticCoordinator integra o autoteste interno (DiagnosticHealth) e o gerenciador de aquisição (AcquisitionManager).

- Não permite iniciar varredura sem estado READY.
- Durante varredura, a interface pode mostrar apenas estado ocupado.
- Revalida o estado de saúde a cada serviço de aquisição.
- Falha crítica em execução aborta a aquisição e invalida a autorização.
- A camada de interface recebe apenas estado de prontidão e snapshot válido; códigos técnicos ficam internos.

O hardware adapter ainda precisa implementar as verificações reais de alimentação e comunicação. O ADS8688 não deve ser presumido como possuidor de ID individual; a estratégia de validação de cada dispositivo deve ser baseada em reset/configuração/readback e conversão conhecida, conforme recursos efetivamente documentados no datasheet e validada no protótipo.
