# GS-NEWGEN — regras de PCB SMD para montagem manual

## Requisito obrigatório
A PCB será 100% SMD e deverá permitir que as primeiras unidades sejam montadas e retrabalhadas manualmente em laboratório, com ferro de solda de ponta fina, pinça, fluxo e, quando disponível, estação de ar quente.

## Encapsulamentos proibidos
- BGA: proibido em toda a placa, sem exceções.
- CSP, WLCSP e componentes com terminais ocultos sob o corpo: proibidos.
- QFN/DFN/LGA: evitar e considerar não permitido na V1, pois os terminais ficam sob o componente e dificultam inspeção e soldagem manual.
- Componentes PTH: não usar na PCB final, salvo exceção formal aprovada pelo responsável do projeto.

## Encapsulamentos preferenciais
- Resistores/capacitores: 0805 como padrão de protótipo; 0603 permitido quando houver motivo de espaço e soldabilidade.
- Diodos/TVS: SMA/SMB/SMC ou SOD-123/SOD-323 conforme dissipação e tensão, preferindo terminais visíveis e acessíveis.
- CIs: SOIC, TSSOP, SSOP e outros gull-wing com terminais expostos.
- Reguladores e drivers: SOIC-8, SOIC-16, TSSOP, SOT-223, DPAK/TO-252 ou D2PAK/TO-263, conforme dissipação.
- ESP32: ESP32-WROOM-32 com terminais castellated periféricos visíveis; prever keepout da antena e área sem cobre conforme datasheet.
- Conectores: SMD com abas de ancoragem mecânica e acesso de solda; validar retenção e esforço dos cabos.

## Regras de layout para soldagem manual
- Preferir pitch de 0,65 mm ou maior para CIs; 0,5 mm só quando componente indispensável e com acesso de inspeção.
- Evitar componentes muito próximos; prever espaço para ponta do ferro e pinça.
- Aumentar pads de passivos e manter dimensões de footprint recomendadas pelo fabricante; não reduzir pads para compactar.
- Usar máscara de solda entre pads sempre que a capacidade do fabricante permitir.
- Adicionar marca de pino 1, polaridade e designador legíveis na serigrafia.
- Reservar área de acesso para ferro, pinça e inspeção visual.
- Colocar test points SMD grandes e acessíveis para 24 V, GND, 5 V, 3V3, SPI, RESET, CS, referências e sinais de calibração.
- Usar jumpers de configuração em pads SMD grandes ou resistores 0805; evitar micro-jumpers.
- Separar a PCB em zonas funcionais com espaço para retrabalho.
- Não posicionar componentes sob conectores, módulos ou dissipadores quando isso impedir soldagem/inspeção.

## Estratégia de fabricação inicial
- Priorizar protótipo de 2 camadas se o roteamento, plano de terra e integridade analógica forem adequados; se a precisão/retorno de corrente exigir, migrar para 4 camadas sem sacrificar soldabilidade.
- Não reduzir a placa apenas para minimizar área. Priorizar acesso, separação analógico/digital, retorno de terra, dissipação e montagem.
- Criar footprints e BOM a partir do datasheet do MPN real, não de bibliotecas genéricas sem validação.
- Para cada CI, confirmar pin pitch, largura do corpo, orientação, pin 1, pad térmico (se houver) e recomendação de land pattern.
- Incluir fiduciais e tooling conforme o fabricante, embora as primeiras unidades sejam manuais.

## Processo recomendado de montagem
1. Inspecionar PCB, máscara, serigrafia e footprints.
2. Soldar passivos de menor perfil primeiro.
3. Soldar CIs gull-wing com fluxo e inspeção ampliada.
4. Soldar módulos e conectores por último.
5. Verificar curtos entre alimentação e GND antes de energizar.
6. Testar reguladores sem ECU conectada.
7. Testar SPI e cada ADC individualmente.
8. Calibrar canais com fonte de tensão de referência e multímetro adequado.
9. Só depois conectar o módulo GS, com proteção e limite de corrente validados.

## Diretriz de arquitetura
A escolha de encapsulamento nunca pode prevalecer sobre precisão, dissipação ou segurança. Se um componente crítico só existir em encapsulamento não soldável manualmente, buscar alternativa equivalente com terminais expostos antes de considerar qualquer exceção. Não liberar exceção BGA/CSP/WLCSP.
