## Descrição do EAP

Um **modelo de EAP (Estrutura Analítica do Projeto)**, é uma representação gráfica/estruturada da decomposição hierárquica do trabalho total de um projeto.

O **modelo de EAP** é uma ferramenta prática que pega o objetivo final (Nível 1) e o desmembra em outras fases principais (Nível 2) até alcançar os entregáveis específicos e pacotes de trabalho (Nível 3 em diante).

Ele funciona como o **mapa visual do escopo**, garantindo que $100\%$ do trabalho necessário para a entrega do projeto esteja devidamente mapeado e organizado.

## Nosso EAP

[![EAP Robô Sumô](./assets/Modelo_EAP.png)](https://canva.link/vh9fqozukoxmvcs){: .center}
/// caption | <
**Figura 1** — EAP Robô Sumô
///
/// caption
Fonte: elaborado pelos autores
///

### Cores

<font color="#e2e986">Quadrado Amarelo:</font>
Representa o projeto que estamos realizando, ou seja, o objetivo final(Nível 1);

<font color="#dd90fc">Quadrado Lilas:</font>
Representa a subdivisão de etapas necessária para reliazar o projeto(Nível 2);

<font color="#7ef0ea">Quadrado Azul:</font>
Representa a parte em que a equipe de software será responsabilizada;

<font color="#afff6e">Quadrado Verde:</font>
Representa a parte em que a equipe de estrutura será responsabilizada;

<font color="#ffa33a">Quadrado Laranja:</font>
Representa a parte em que a equipe de eletrônica será responsabilizada;

<font color="#a51fff">Quadrado Roxo:</font>
Representa a parte em que td o grupo será responsabilizado;

### Detalhamento

| Código | Pacote de Trabalho / Tópico | Descrição |
| :--- | :--- | :--- |
| **1.0** | <font color="#e2e986"> **Desenvolvimento do Robô Sumô**| Projeto global. |
| **1.1** |<font color="#dd90fc"> **Análise** | Fase de levantamento das regras e planejamento da arquitetura e algoritmos básicos. |
| 1.1.1 | <font color="#7ef0ea"> Licitação de Requisitos e priorização (MoSCoW) | Mapeamento das necessidades e regras do robô. |
| 1.1.2 | <font color="#a51fff"> Cronograma e formação dos sub-grupos | Definição dos prazos do projeto e divisão das tarefas entre a equipe. |
| 1.1.3 | <font color="#7ef0ea"> Arquitetura e Máquina de Estado | Estruturação dos estados de operação e fluxo de decisões do robô. |
| 1.1.4 | <font color="#ffa33a"> Algoritmo para o funcionamento dos sensores | Programação da leitura e tratamento de dados dos sensores de borda e presença. |
| 1.1.5 | <font color="#ffa33a"> Rotinas de navegação | Lógica de movimentação. |
| 1.1.6 | <font color="#7ef0ea"> Algoritmo de Prioridade | Regra de decisão para priorizar ações críticas. |
| **1.2** |<font color="#dd90fc"> **Desenho/Simulação** | Fase de projeto gráfico, modelagem 3D, cálculos e esquemas eletrônicos. |
| 1.2.1 | <font color="#afff6e"> Simulação da estrutura, verificação de impacto | Análise virtual de resistência mecânica e colisões do robô. |
| 1.2.2 | <font color="#7ef0ea"> Diagramas | Elaboração dos esquemas de blocos, fluxogramas e conexões do sistema. |
| 1.2.3 | <font color="#afff6e"> Modelagem 3D (CAD) do chassi | Desenho computacional das peças e do chassi dentro dos limites. |
| 1.2.4 | <font color="#ffa33a"> Controle do LED e rotina de espera do robô | Programação da temporização obrigatória e sinalização visual antes do combate. |
| 1.2.5 | <font color="#afff6e"> Mecanismo de descida automática da rampa | Projeto da rampa expansível acionada após o início da partida. |
| 1.2.6 | <font color="#ffa33a"> Circuito de potência, ponte H e filtro de proteção | Dimensionamento dos acionadores dos motores e sistemas de proteção elétrica. |
| 1.2.7 | <font color="#afff6e"> Kill Switch e botão de start/reset | Inclusão da chave de emergência física e botões de acionamento do robô. |
| 1.2.8 | <font color="#ffa33a"> Esquema Elétrico e layout da placa de circuito impresso | Desenho do circuito elétrico e confecção do layout da PCB customizada. |
| **1.3** |<font color="#dd90fc"> **Construção/Codificação** | Fase de fabricação física, montagem mecânica e embarque do código-fonte. |
| 1.3.1 | <font color="#afff6e"> Construção do robô sumô | Usinagem, impressão 3D e montagem da estrutura física do chassi. |
| 1.3.2 |<font color="#ffa33a"> Montagem dos sensores | Fixação e conexão dos sensores de pista e distância na estrutura. |
| 1.3.3 | <font color="#7ef0ea"> Codificação do robô | Gravação do firmware final no microcontrolador do robô. |
| **1.4** |<font color="#dd90fc"> **Testes/Relatório** | Fase de validação em pista, ajustes finais e documentação técnica. |
| 1.4.1 | <font color="#afff6e"> Sistema de alimentação e verificação de carga | Testes de autonomia da bateria e gerenciamento de energia dos circuitos. |
| 1.4.2 | <font color="#a51fff"> Teste em pista | Ensaios práticos de navegação e combate no dojo real. |
| 1.4.3 | <font color="#afff6e"> Validação da dimensão do robô e verificação do peso | Checagem das medidas de envelope e limite máximo de massa do robô. |
| 1.4.4 |<font color="#a51fff"> Relatório Técnico e manual de instrução | Documentação final do projeto e instruções de uso do robô. |
/// caption | <
**Tabela 1** — Detalhamento do EAP
///
/// caption
Fonte: elaborado pelos autores
///

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 13/09/2026 | Criação do documento  | [André Gomes](https://gitlab.com/andrezinhojoao3) |  Laís Soares |
| 1.0 | 14/09/2026 | Caption do diagrama, atualizar imagem com maior resolução  | [Laís Soares](https://gitlab.com/Laisczt) |   |
| 1.1| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares
