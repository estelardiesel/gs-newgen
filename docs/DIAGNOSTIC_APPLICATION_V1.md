# Integração aplicação diagnóstico + UI + aquisição

DiagnosticApplication integra:
- DiagnosticCoordinator: autorização e serviço da aquisição;
- AcquisitionManager: progresso e snapshot;
- UiController: navegação e estados de tela;
- channel_display_model: formatação dos canais da página atual.

A camada é independente de TFT_eSPI, GPIO e SPI. A aplicação de plataforma deverá:
1. Executar autoteste interno e alimentar DiagnosticHealth com resultados reais.
2. Fazer debounce dos botões e chamar os métodos apropriados.
3. Passar millis() atual a startFromOperator().
4. Chamar service() cooperativamente no loop.
5. Renderizar estado/tabela usando o modelo apresentado.

Não usar start via onButton(START) desta classe na camada de hardware; chamar startFromOperator(millis()) para timestamp real.

O valor exibido depende de calibração aprovada e de transferência ADC/front-end validados. O teste nativo usa dados sintéticos e não certifica medições físicas.
