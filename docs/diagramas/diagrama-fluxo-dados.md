# Diagrama de Fluxo de Dados (DFD)

## Introdução

O Diagrama de Fluxo de Dados (DFD) é uma técnica de modelagem que representa como os dados se movem entre entidades externas, processos e depósitos de dados dentro de um sistema. Ele não descreve fluxo de controle nem sequência temporal, mas sim **o que entra, o que é processado e o que sai** de cada parte do sistema.

Para o robô de sumô, o DFD é usado para mapear como as informações captadas do ambiente (limites do dojô, posição do oponente, comandos do operador) são transformadas em comandos de movimento.

## Metodologia

**Motivo da escolha:** o DFD foi escolhido por deixar explícita a separação entre percepção (sensores), decisão (estratégia) e ação (atuadores), facilitando a identificação de requisitos funcionais de cada subsistema.

**Objetivo:** organizar visualmente o fluxo de informação do robô em dois níveis de abstração, servindo de base para detalhamento posterior dos componentes reais.

**Passos realizados:**

1. Definição das entidades externas que interagem com o robô (operador, dojô, oponente).
2. Modelagem do diagrama de contexto (nível 0), tratando o robô como processo único.
3. Decomposição do processo central em subprocessos internos (nível 1): detecção de sensores, processamento de estratégia e controle de motores.
4. Validação da lógica geral do fluxo: entrada → detecção → decisão → atuação → saída.

## Diagramas

### Nível 0 — Diagrama de contexto

Representa o robô como uma caixa-preta, mostrando apenas as entradas e saídas em relação ao ambiente.

Resumo do fluxo de dados representado:

Passo 1: Operador, dojô e oponente

Passo 2: Robô de sumô (processo único)

Passo 3: Movimento do robô

![Diagrama de contexto (nível 0) do DFD do robô de sumô](../assets/dfd-nivel-0-contexto.png){: .center}
/// caption | <
**Figura 1** — diagrama de contexto (nível 0).
///
/// caption
Fonte: N. Gabryel, 2026.
///

### Nível 1 — Diagrama detalhado

Abre o processo central em subprocessos, mostrando o caminho interno da informação.

Resumo do fluxo de dados representado:

Passo 1: Ambiente / operador

Passo 2: Detectar sensores (borda e oponente)

Passo 3: Tratamento de sensores (interpretação dos sinais)

Passo 4: Processar estratégia (decisão de movimento)

Passo 5: Controlar motores (comandos de acionamento)

Passo 6: Atuadores (rodas/motores)

![Diagrama detalhado (nível 1) do DFD do robô de sumô](../assets/dfd-nivel-1-detalhado.png){: .center}
/// caption | <
**Figura 2** — diagrama detalhado (nível 1).
///
/// caption
Fonte: N. Matheus; N. Gabryel, 2026.
///

## Requisitos Elicitados

**Legenda da Tabela 1:**

- DFx: Requisito funcional nº x elicitado pelo Diagrama de Fluxo de Dados

O DFD não introduz requisitos novos: ele mapeia, sobre cada fluxo e cada processo do diagrama, requisitos já elicitados pelas técnicas de [análise de documentos](../Elicitacao/analise-documentos.md), [análise de documentos e tarefas](../Elicitacao/analise-documentos-e-tarefas.md), [benchmarking](../Elicitacao/benchmarking.md) e [brainstorming](../Elicitacao/brainstorm/README.md). A coluna "Rastreabilidade" aponta para os códigos RF consolidados na [junção dos requisitos](../Elicitacao/juncao-requisitos.md) e priorizados pela técnica [MoSCoW](../Elicitacao/priorizacao.md).

| ID | Elemento do diagrama | Descrição | Rastreabilidade |
| ------ | ------ | ------ | ------ |
| DF1 | Entidade "Operador" → processo central (nível 0) | O robô deve receber do operador o comando manual de largada que autoriza o início da operação autônoma. | RF14, RF20 |
| DF2 | Entidade "Dojô" → "Detectar sensores" | O robô deve captar os limites do dojô por meio de sensores ópticos voltados ao piso. | RF01, RF13 |
| DF3 | Entidade "Oponente" → "Detectar sensores" | O robô deve captar a distância e a posição relativa do oponente por meio dos sensores de distância. | RF08, RF13, RF16 |
| DF4 | "Detectar sensores" → "Tratamento de sensores" | O robô deve converter os sinais brutos dos sensores em grandezas interpretáveis, como o tempo de resposta do ultrassônico em distância. | RF05 |
| DF5 | Processo "Tratamento de sensores" | O robô deve filtrar os sinais tratados contra falsos positivos e aplicar os limiares calibrados antes de usá-los na decisão. | RF49, RF51 |
| DF6 | "Tratamento de sensores" → "Processar estratégia" | O robô deve processar uma estratégia de movimento a partir dos dados tratados dos sensores, alternando entre os estados de busca, ataque e evasão. | RF12, RF17, RF33 |
| DF7 | "Processar estratégia" → "Controlar motores" | O robô deve converter a estratégia definida em comandos de acionamento dos motores, ajustando sentido e velocidade. | RF38, RF44, RF46 |
| DF8 | "Controlar motores" → "Atuadores" / saída "Movimento do robô" | O robô deve entregar aos atuadores os comandos que produzem o movimento observável pelo ambiente, incluindo a frenagem e a inversão de rotação na detecção da borda. | RF02, RF04, RF24 |
/// caption | <
**Tabela 1** — requisitos funcionais
///
/// caption
Fonte: N. Matheus, 2026.
///


## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 01/09/2026 | Criação do esqueleto do DFD (componentes genéricos) | [Matheus Barros do Nascimento](https://gitlab.com/ninjahaiyai) | [Davi Pierre](https://github.com/DaviPierre) |
| 0.2 | 01/09/2026 | Adição dos diagramas de contexto (nível 0) e detalhado (nível 1) | [gabryelns](https://gitlab.com/gabryelns) | [Davi Pierre](https://github.com/DaviPierre) |
| 0.3 | 14/09/2026 | Sincronização do passo a passo do nível 1 com a camada de tratamento de sensores adicionada na imagem | [Matheus Barros do Nascimento](https://gitlab.com/ninjahaiyai) | [Davi Pierre](https://github.com/DaviPierre) |
| 1.0 | 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares | [Davi Pierre](https://github.com/DaviPierre) |
| 1.1 | 22/09/2026 | Padronização do layout do documento conforme o modelo de estrutura | [Matheus Barros do Nascimento](https://gitlab.com/ninjahaiyai) | [Davi Pierre](https://github.com/DaviPierre) |
| 1.2 | 22/09/2026 | Complemento da seção "Requisitos Elicitados" com rastreabilidade aos requisitos consolidados (RF) | [Matheus Barros do Nascimento](https://gitlab.com/ninjahaiyai) | [Davi Pierre](https://github.com/DaviPierre) |
