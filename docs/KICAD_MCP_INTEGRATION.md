# Integração KiCad + MCP + GitHub — GS-NEWGEN

## Objetivo
Usar KiCad localmente para editar esquemáticos/PCB, um servidor MCP local para análise e automação assistida, e GitHub privado como controle de versão e histórico oficial.

## Limite importante
Um servidor MCP KiCad normalmente executa na máquina onde o KiCad está instalado e acessa arquivos locais. O GitHub não hospeda automaticamente esse processo MCP. O GitHub armazena os arquivos KiCad versionados; o MCP local opera sobre a cópia de trabalho sincronizada via Git.
A integração GitHub conectada ao ChatGPT permite ler e gravar arquivos do repositório, mas não abre nem executa o KiCad local nesta sessão.

## Servidor MCP recomendado para avaliação
Seeed Studio — https://github.com/Seeed-Studio/kicad-mcp-server
README: https://github.com/Seeed-Studio/kicad-mcp-server#readme

O README descreve suporte a KiCad 8+, recomenda KiCad 9/10, usa kicad-cli e oferece:
- análise de esquemáticos, componentes e nets;
- análise de PCB e footprints;
- geração e rastreamento de netlist;
- ERC e DRC por kicad-cli;
- análise de pinos/conflitos;
- geração de arquivos de teste e gestão de projeto.

O servidor deve ser instalado e executado localmente. Para análise PCB completa, o README recomenda o Python distribuído com KiCad para disponibilizar pcbnew. Antes de instalar, revisar licença, dependências, versões e permissões.

Alternativa maior: https://github.com/mixelpixx/KiCAD-MCP-Server. Tem conjunto amplo de ferramentas, mas é mais complexo; não é nossa primeira escolha para começar.

## Fluxo de trabalho
1. Instalar KiCad 9 ou 10 no computador de desenvolvimento.
2. Clonar o repositório privado estelardiesel/gs-newgen.
3. Criar/editar arquivos em hardware/kicad/ usando KiCad.
4. Configurar o MCP local apontando para o diretório clonado.
5. Usar MCP para inspeção, netlists, ERC/DRC e análises.
6. Salvar alterações e revisar diffs.
7. Commit e push para branch de desenvolvimento.
8. Abrir Pull Request para revisão antes de integrar na branch principal.

## Estrutura recomendada
hardware/kicad/
- gsnewgen-acquisition-8ch/ (prova de conceito)
- gsnewgen-controller/ (ESP32/TFT/botões)
- libraries/symbols/
- libraries/footprints/
- fabrication/ (Gerbers, drill, BOM e pick-and-place liberados)

## Política de segurança e qualidade
- Não permitir que agente/MCP faça push direto para main sem revisão.
- Não gerar Gerbers de produção sem ERC/DRC aprovado e revisão humana.
- Fixar versões do KiCad e bibliotecas.
- Guardar bibliotecas customizadas necessárias no repositório, observando licenças.
- Não versionar cache, lockfiles temporários, backups automáticos ou dados pessoais.
- Nunca conectar ECU real com base apenas em ERC/DRC; validação elétrica e ensaios de bancada são obrigatórios.

## Configuração MCP
A configuração depende do sistema operacional, caminho de instalação do KiCad/Python e cliente MCP utilizado. Não colocar tokens GitHub, senhas ou credenciais no arquivo versionado.
Use o exemplo oficial do repositório do servidor escolhido e ajuste o caminho local do projeto.

## Próximo passo
Confirmar computador/sistema operacional e versão do KiCad; depois preparar instruções de instalação e configuração MCP específicas para essa máquina.
