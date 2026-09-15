> ⚠️ **Documento temporário. Passível de mudançaas no decorrer da decisão de componentes e decisões do projeto**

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

Passo 1: Operador, Dojô e Oponente -> Passo 2: Robô de sumô (processo único) -> Passo 3: Movimento do robô

![Diagrama de contexto (nível 0) do DFD do robô de sumô](../assets/dfd-nivel-0-contexto.png){: .center}
/// caption | <
**Figura 1** — diagrama de contexto (nível 0).
///
/// caption
Fonte: elaborado pelos autores.
///

### Nível 1 — Diagrama detalhado

Abre o processo central em subprocessos, mostrando o caminho interno da informação.

Passo 1: Ambiente / operador -> Passo 2: Detectar sensores (borda e oponente) -> Passo 3: Tratamento de sensores (interpretação dos sinais) -> Passo 4: Processar estratégia (decisão de movimento) -> Passo 5: Controlar motores (comandos de acionamento) -> Passo 6: Atuadores (rodas/motores)

![Diagrama detalhado (nível 1) do DFD do robô de sumô](../assets/dfd-nivel-1-detalhado.png){: .center}
/// caption | <
**Figura 2** — diagrama detalhado (nível 1).
///
/// caption
Fonte: elaborado pelos autores.
///

## Requisitos Elicitados

Obs.: os requisitos abaixo são **provisórios**, derivados diretamente dos subprocessos do diagrama. Devem ser revisados e detalhados quando os componentes reais forem definidos.

**Legenda das Tabelas 1 e 2:**

- DFx: Requisito funcional nº x elicitado pelo Diagrama de Fluxo de Dados
- DFNx: Requisito não funcional nº x elicitado pelo Diagrama de Fluxo de Dados

Os requisitos DFx/DFNx aqui listados são uma síntese visual dos subprocessos do diagrama e já haviam sido elicitados, com mais detalhe, pelas técnicas de [análise de documentos](../Elicitacao/analise-documentos.md) e [benchmarking](../Elicitacao/benchmarking.md). A coluna "Rastreabilidade" indica os requisitos correspondentes nesses documentos.

| ID | Descrição | Rastreabilidade |
| ------ | ------ | ------ |
| DF1 | O robô deve detectar os limites do dojô. | RF05, RF06 (análise de documentos) / RF04, RF05, RF26 (benchmarking) |
| DF2 | O robô deve detectar a posição do oponente. | RF08, RF20 (análise de documentos) / RF02, RF03, RF07, RF14 (benchmarking) |
| DF3 | O robô deve processar uma estratégia de movimento a partir dos dados dos sensores. | RF09, RF12 (análise de documentos) / RF04, RF09, RF13, RF16 (benchmarking) |
| DF4 | O robô deve converter a estratégia definida em comandos de acionamento dos motores. | RF07, RF10 (análise de documentos) / RF05 (benchmarking) |
/// caption | <
**Tabela 1** — requisitos funcionais
///
/// caption
Fonte: elaborado pelos autores a partir do DFD.
///

| ID | Descrição | Rastreabilidade |
| :-- | -------: | :-- |
| DFN1 | O ciclo detecção → decisão → atuação deve ocorrer em tempo hábil para reagir durante a partida. | RNF13 (análise de documentos) / RF25 (benchmarking) |
/// caption | <
**Tabela 2** — requisitos não funcionais
///
/// caption
Fonte: elaborado pelos autores a partir do DFD.
///

## Bibliografia

> A referenciar (ex.: material da disciplina sobre elicitação de requisitos e notação de DFD).

## Histórico de Versões

| Versão | Data | Descrição | Autor |
| ---- | ------ | --------- | ----- |
| 0.1 |01/09/2026 | Criação do esqueleto do DFD (documento temporário, componentes genéricos) | [Ninja Haiyai](https://gitlab.com/ninjahaiyai) |
| 0.2 |01/09/2026 | Adição dos diagramas de contexto (nível 0) e detalhado (nível 1) | [gabryelns](https://gitlab.com/gabryelns) |
| 0.3 |14/09/2026 | Sincronização do passo a passo do nível 1 com a camada de tratamento de sensores adicionada na imagem | [Ninja Haiyai](https://gitlab.com/ninjahaiyai) |
| 1.0| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares