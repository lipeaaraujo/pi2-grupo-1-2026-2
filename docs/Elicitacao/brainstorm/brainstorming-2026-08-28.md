# Brainstorming 28/08

## Metodologia

Para realização da técnica, nos reunimos presencialmente em um grupo de 15 participantes, sendo que um deles assumiu o papel de facilitador. Utilizamos a ferramenta **Excalidraw** como quadro branco virtual para registrar as ideias geradas durante a sessão.

Três integrantes da equipe elaboraram um conjunto de perguntas, em seguida, os mesmos votaram nas que seriam melhores para serem aplicadas durante a sessão de brainstorming. No total foram 6 questões utilizadas, que serviram como guia para a discussão e exploração de ideias. Cada pergunta seria uma rodada e o grupo teria até 5 minutos para responder cada pergunta, garantindo que todos tivessem a oportunidade de contribuir com suas perspectivas. 


| **Membros**                       | **Função**    |
| --------------------------------- | ------------- |
| Felipe Amorim de Araújo | Facilitador   |
| Brunna Louise Martins Rocha      | Participante  |
| Maria Eduarda Barbosa Santos      | Participante  |
| Rodrigo de Andrade Lima Orlandi | Participante  |
| André João Cordeiro Gomes       | Participante  |
| Larissa Stéfane Barboza Santos | Participante  |
| Samuel Campos Rocha              | Participante  |
| Ian Lima da costa                | Participante  |
| Laís Cecília Soares Paes         | Participante  |
| Guiherme Silva Dutra             | Participante  |
| Davi Gonçalves Akegawa Pierre    | Participante  |
| Pedro Cabeceira de Freitas       | Participante  |
| Angelo Gabriel de Andrade dos Santos  | Participante  |
| Pedro Cabeceira de Freitas       | Participante  |
/// caption | <
**Tabela 1** — Envolvidos no Brainstorming
///
/// caption
Fonte: B. Maria Eduarda. 2026.
///

### Perguntas

- Quais informações o robô precisa identificar durante a luta para tomar uma decisão?
- Quais ações o robô deve ser capaz de executar e em quais situações cada ação deve acontecer?
- Onde é o ponto fraco do rôbo: se um adversário quisesse nos derrotar, por onde ele atacaria?
- Quais processos devem ter prioridade quando o robô estiver sendo jogado para fora da arena?
- Quais processos devem ser os primeiros a iniciarem?
- O que é o nosso ponto inovador: o que nos diferencia de um robô genérico?

As respostas foram registradas no quadro branco virtual, permitindo uma visualização clara e organizada das ideias.

![Quadro excalidraw](./assets/quadro-branco-brainstorming.png){: .center}
/// caption | <
**Figura 1** — Quadro *Excalidraw*
///
/// caption
Fonte: A. Felipe. 2026.
///


## Requisitos Elicitados

**Legenda das Tabelas 2 e 3:**

- BSx: Requisito funcionais nº x elicitado pelo Brainstorming
- BSNx: Requisito não funcionais nº x elicitado pelo Brainstorming


| ID | Descrição |
| -- | -------- |
| BSRF3-1 | O robô deve comunicar-se com seus sensores para identificar o inimigo e os limites da arena. |
| BSRF3-2 | O robô deve identificar a posição relativa do inimigo durante a batalha. |
| BSRF3-3 | O robô deve movimentar-se para procurar o inimigo quando ele não estiver sendo detectado. |
| BSRF3-4 | O robô deve avançar em direção ao inimigo quando ele for identificado. |
| BSRF3-5 | O robô deve recuar ao detectar a linha de limite da arena. |
| BSRF3-6 | O robô deve reposicionar-se quando detectar um ataque vindo pelas laterais ou pela traseira. |
| BSRF3-7 | O robô deve manter o rastreamento do inimigo durante a batalha sempre que possível. |
| BSRF3-8 | O robô deve priorizar ações de prevenção de saída da arena sobre ações de ataque. |
| BSRF3-9 | O robô deve controlar a descida da rampa após o período inicial da batalha. |
| BSRF3-10 | O robô deve controlar os LEDs de sinalização de acordo com o estado inicial da batalha. |
| BSRF3-11 | O robô deve controlar um temporizador para respeitar os 5 segundos iniciais antes de iniciar suas ações. |
| BSRF3-12 | O robô deve ajustar a atuação dos motores conforme o estado atual de combate. |
| BSRF3-13 | O robô deve possuir estados distintos para busca, ataque, empurrão, reposicionamento e fuga da borda. |
| BSRF3-14 | O robô deve retornar à busca pelo inimigo após concluir uma ação de evasão da borda. |
/// caption | <
**Tabela 2** — Requisitos funcionais
///
/// caption
Fonte: autores.
///

| ID | Descrição |
| -- | --------- |
| BSRN3-1  | O sistema deve processar novas leituras dos sensores e atualizar sua decisão em intervalos de até **100 ms**. |
| BSRN3-2  | O sistema deve iniciar uma ação de recuo em até **150 ms** após a detecção da linha de limite da arena. |
| BSRN3-3  | O sistema deve detectar uma falha na descida da rampa em até **1 segundo** após o acionamento. |
| BSRN3-4  | O sistema deve atualizar as informações de posição do inimigo pelo menos **10 vezes por segundo**, enquanto ele estiver dentro do alcance dos sensores. |
| BSRN3-5  | O processamento da detecção dos limites da arena deve possuir prioridade superior aos processos de busca e ataque. |
| BSRN3-6  | O sistema deve manter pelo menos **20% da memória RAM disponível** durante a execução normal da batalha. |
| BSRN3-7  | O sistema deve executar continuamente durante uma batalha de pelo menos **5 minutos**, sem reinicialização ou travamento. |
| BSRN3-8  | A inicialização dos sensores, atuadores e processos essenciais deve ser concluída em até **3 segundos** após o robô ser ligado. |
| BSRN3-9  | O sistema deve identificar a indisponibilidade de um sensor essencial em até **1 segundo** após a falha ou ausência de resposta. |
| BSRN3-10 | O software deve separar os módulos de sensoriamento, tomada de decisão e atuação, permitindo modificar um deles sem necessidade de alterar os demais. |
| BSRN3-11 | O sistema deve respeitar uma variação máxima de **±100 ms** no temporizador dos 5 segundos iniciais da batalha. |
| BSRN3-12 | Os processos essenciais de detecção de borda e controle dos motores devem continuar executando mesmo quando um processo secundário apresentar falha. |
/// caption | <
**Tabela 3** — Requisitos não funcionais
///
/// caption
Fonte: Autores
///

## Bibliografia

> GEEKSFORGEEKS. What is Brainstorming? GeeksforGeeks, 23 jul. 2025. Disponível em: [https://www.geeksforgeeks.org/business-communication/brainstorming/](https://www.geeksforgeeks.org/business-communication/brainstorming/). Acesso em: 27 ago. 2026.

> UNIVERSIDADE FEDERAL DE SANTA CATARINA. Técnicas de Elicitação de Requisitos - Brainstorming. Retraining. Disponível em: [https://retraining.inf.ufsc.br/guia/app/classificacoes/tecnicas-de-elicitacao-de-requisitos/entidades/tecnicas-de-elicitacao-de-requisitos-brainstorming](https://retraining.inf.ufsc.br/guia/app/classificacoes/tecnicas-de-elicitacao-de-requisitos/entidades/tecnicas-de-elicitacao-de-requisitos-brainstorming). Acesso em: 31 jul. 2024.

> DEVMEDIA. Técnicas para Levantamento de Requisitos. Disponível em: [https://www.devmedia.com.br/tecnicas-para-levantamento-de-requisitos/9151](https://www.devmedia.com.br/tecnicas-para-levantamento-de-requisitos/9151). Acesso em: 31 jul. 2024.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 01/09/2026 | Criação da estrutura inicial + perguntas | [Felipe Amorim](https://gitlab.com/lipeaaraujo) |  [Maria Barbosa](https://gitlab.com/m4dud01) |
| 0.2 | 01/09/2026 | Adição do quadro excalidraw e tabela de requisitos | [Felipe Amorim](https://gitlab.com/lipeaaraujo) |  [Maria Barbosa](https://gitlab.com/m4dud01) |
| 0.3 | 01/09/2026 | Correções em metodologia + adição tabela de Envolvidos no Brainstorming | [Maria Barbosa](https://gitlab.com/m4dud01) | [Davi Pierre](https://github.com/DaviPierre) |
| 0.4 | 01/09/2026 | Trocando ids das tabelas  | [Felipe Amorim](https://gitlab.com/lipeaaraujo) |  Lais Soares |
| 0.5| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares | [Davi Pierre](https://github.com/DaviPierre) |
