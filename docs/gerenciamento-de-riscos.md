# Gerenciamento de Riscos

O gerenciamento de riscos foi realizado de acordo com o PMBOK, que delimita 4 fases, assim como demonstrado na imagem 1. Dessas etapas, as etapas de Monitoramento e Controle de Riscos não estarão dispostas nesta seção.

<font size="3"><p style="text-align: center">**Imagem 1 - Fases de Gerenciamento de Risco do PMBOK** </p></font>

![Fases de Gerenciamento de Risco do PMBOK](assets/fasesPMBOK.png)

<center>

Fonte: M. Raphael; B. Maria. 2026.

</center>


## Planejamento de Risco

O planejamento de risco é a etapa inicial do gerenciamento de riscos. São atribuídas nesta etapa organização sobre o processo de gerenciamento, declara-se os dados levados em conta para todo o processo e define-se modelos referenciais para o resto do processo, como a estrutura analítica dos riscos (EAR) e Definição de escalas de impacto. (Wikibooks, [s.d.], apud Faria, 2013).

### Responsabilização

- Foi decidido em reunião do dia 04/09/2026 que o gerenciamento de riscos seria de responsibilidade principal dos membros Raphael Mendes da Silva e Maria Eduarda Barbosa Santos.
- Também foi decidida em reunião do dia 04/09/2026 que seria dado 4 dias (desses, só 1 dia útil) de duração para a realização do gerenciamento de riscos.

### Dados levados em conta

Foram levados em conta no Gerenciamento de Risco as questões e resultados obtidos em:

- Reuniões, atas de reuniões e técnicas realizadas em reuniões, como os vários brainstorms realizados.
- Requisitos funcionais e não funcionais priorizados.
- Arquitetura do produto.
- Cronograma.

### Estrutura analítica dos riscos (EAR)

Segundo o Faria (2013), essa técnica é fundamental para identificar as categorias de riscos. Wikibooks ([s.d.], apud Faria, 2013) define EAR como uma listagem hierárquica de categorias e subcategorias dos riscos a serem identificados, destacando onde os riscos podem aparecer. A imagem 2 demonstra o EAR desenvolvido.

<font size="3"><p style="text-align: center">**Imagem 2 - EAR** </p></font>

![ear](assets/ear.png)

<center>

Fonte: M. Raphael; B. Maria. 2026.

</center>


## Identificação dos Riscos

A identificação de riscos é a etapa responsável por identificar e listar os riscos envolvidos no projeto de fato. A identificação dos riscos foi realizada principalmente através da:

* Áreas de risco mais prováveis levantadas pelo EAR;
* Revisão da documentação do projeto, principalmente das atas e gravações de reuniões anteriores; e
* Sugestões de membros da equipe envolvidos no desenvolvimento de cada área do projeto.

Para representar os riscos identificados de forma organizada e sua conexão com as áreas de risco do EAR, utilizou-se o *diagrama de Ishikawa*, conforme proposto no livro do Maximiano (2008, apud Faria, 2013).

<font size="3"><p style="text-align: center">**Imagem 3 - Diagrama de Ishikawa** </p></font>

![ishikawa](assets/ishikawa.png)

<center>

Fonte: M. Raphael; B. Maria. 2026.

</center>


## Análise de Riscos e Planejamento de Resposta

A análise de risco foi **qualitativa** com a construção de uma **matriz de probabilidade e impacto** através de uma reunião com os líderes de cada subgrupo. As probabilidades e o impaccto possíveis são "baixa", "média" e "alta". Os riscos foram categorizados através do EAR para facilitar a identificação. 

Já o planejamento de resposta, especificamente a construção de prevenções, mitigações e planos de contingência, foi realizada na mesma reunião.

A reunião de construção da matriz de probabilidade e impacto pode ser consultada aqui: [Vídeo da reunião](https://youtu.be/dayHr0mzWO4).

<font size="3"><p style="text-align: center">**Tabela 1 - Matriz de Probabilidade e Impacto**</p></font>

| Risco | Categoria | Probabilidade | Impacto |  Plano de contigência | 
| ----- | --------- | ------------- | ------- | --------- |  
| Risco de superaquecimento em geral. | Tolerância a falhas | Médio | Alto | Realização de cálculos prévios para evitar o risco. Caso queime será realizado a compra de um novo componente ou estrutura. |
| Risco da rampa ficar presa ao chão. | Precisão | Baixo | Alto | Aumentar a altura mínima da rampa. | 
| Risco de corrente muito alta no motor. | Integração | Médio | Alto | Desenvolver circuito de proteção para evitar queimar. |
| Risco de preço alto. | Fornecedores | Médio | Médio | Fabricação de estruturas e utilização de componentes mais em conta. |
| Risco de pouca participação no pagamento do valor total do projeto. | Recursos | Médio | Médio | Agiotagem e cobrança com spam de mensagem de pagamento. | 
| Risco de evasão dos integrantes do grupo. | Gestão de Pessoas | Médio | Médio | Replanejamento de atividades e redistribuição de responsáveis. | 
| Risco de poucas pessoas capazes nas tecnologias que possuímos. | Capacitação | Baixo | Médio | Planejamento de capacitação e treinamento. |
| Risco de peso acima do esperado.  | Recursos | Baixo | Alto | Fatiar o robô, serrando peças e carcaças. |
| Risco de peso abaixo do esperado.  | Recursos | Baixo | Baixo | Inserir materiais extras que sejam pesados. |
| Risco de comprar componentes que não serão utilizados. | Recursos | Baixo | Médio | Guardar as notas fiscais para devolução. |
| Risco de participação desigual dos integrantes. | Gestão de Pessoas | Alta | Médio | Replanejamento e reprovação para os que não querem participar. |
| Risco de sensores descalibrados. | Precisão | Médio | Baixo | Recalibrar ou compensar descalibração via software. | 
| Risco de sensores com baixa qualidade. | Precisão | Baixo | Alto | Planejamento prévio das compras, testes dos sensores e, em último caso, a compra alternativa. | 
| Riscos de falhas dos subsistemas e componentes por danos físicos. | Tolerância a falhas | Médio | Alto | Compactação da estrutura para peças, como rodas, não ficarem expostas e poderem ser danificadas mais facilmente. Além disso, a preparação do chassi para o impacto. |
| Risco de testes pouco compreensíveis. | Tolerância a falhas | Médio | Baixo | Alocar mais tempo para testar e trabalhar com o robô. | 
| Risco da priorização incorreta de atividades. | Priorização | Médio | Alto | Aumentar a comunicação com os integrantes para alinhamentos e revisão de decisões. |
| Risco de componentes de diferentes voltagens. | Integração | Baixo | Alto | Utilizar módulo step-down de proteção para evitar queimar.  | 
| Risco de alta taxa de amostragem dos sensores, aumentando o processamento. | Desempenho | Alto | Alto | Utilizar linguagem Rust para lidar com múltiplos processamentos. | 
| Risco de softwares exigindo muito tempo de processamento. | Desempenho | Médio | Alto | Otimizar o código. |
| Risco de indisponibilidade do componente. | Fornecedores | Baixo | Médio | Substituir por um outro componente similar. | 
| Risco do componente com defeito de fábrica. | Fornecedores | Baixo | Alto | Testar previamente, dentro do prazo de devolução, e comprar reposição caso detectado. |
| Risco na falha da comunicação entre as pessoas. | Gestão de Pessoas | Alta | Médio | Alinhamentos frequentes. |
| Risco de falta de planejamento prévio nos prazos. | Prazos | Médio | Alto | Aceitar risco. Caso seja detectado atrasos por isso, juntar time de emergência para realizar atividades pendentes em tempo recorde. | 
| Risco de atrasos da equipe. | Prazos | Alto | Alto | Detectar antes do último dia do prazo e realizar plano de realocação de responsáveis nas atividades. |
| Risco de atrasos nas entregas do fornecedor. | Fornecedores | Médio | Médio | Comprar componentes e materiais do fornecedor mais próximo localmente. |
| Risco de mudanças repentinas prejudiciais para os prazos. | Prazos | Médio | Alto | Aceitar risco e realizar replanejamento caso ocorra. |  
| Risco de falta de planejamento para treinamentos. | Capacitação | Baixo | Médio | Consulta aos professores e a recursos de internet sobre o conteúdo a ser treinado. |
| Risco de falta de organização prévia nas atividades. | Gestão de Pessoas | Médio | Médio | Replanejamento e realocação de pessoas. |
| Risco de conflito de horários. | | Médio | Baixo | Priorização da realização das atividades no presencial. |
| Risco do conjunto roda/pneu terem pouca aderência (baixo coeficiente de atrito). | Desempenho | Baixo | Médio | Roda desenvolvida especialmente para aumentar o coeficiente de atrito. |
| Risco de GPIOs insuficientes no microcontrolador. | Integração | Baixo | Médio | Reduzir o número de sensores ou comprar mais um microcontrolador. | 
| Risco de estrutura além do limite de dimensões. | Integração | Baixo | Alto | Uso de motores em posições paralelas ao invés de alinhados e uso de engrenagens para deixar as rodas menos expostas. | 
| Risco das correntes soltarem ou arrebentarem. | Integração | Baixo | Alto | Uso de emenda para firmar as correntes.| 
| Risco da roda não aguentar o torque do motor. | Integração | Médio | Alto | O material da roda ser adequada ao motor.  |  
| Risco de incompatibilidade entre subsistemas. | Integração | Baixo | Alto | Realizar testes e a escolha compativel entre os componentes e o software. |
| Risco no alinhamento das rodas. | Integração | Médio | Alto | Simplificação do eixo de transmissão e inserir corrente para alinhá-las para prevenção. |
| Risco de não desenvolverem o chassi no prazo. | Prazos | Médio | Alto | Aceitar e realizar o mais rápido possível. |
| Risco de falha na instalação do motor. | Integração | Baixo | Alto | Realização da capacitação dos integrantes responsáveis. |
| Risco na fabricação da roda | Tolerância a falhas | Médio | Médio | Construção de roda de emergência de policetal não impressas em impressoras 3D. Policetal é um material amplamente disponível. |
| Risco na fabricação do pneu | Tolerância a falhas | Médio | Médio | Realização da capacitação dos integrantes responsáveis. |
| Risco do material escolhido ser indevido para a impressão 3D da peça. | Fornecedores | Baixo | Alto | Capacitação preventiva para a escolha de materiais. Caso ocorra, aceitamos o risco. |

<center>

Fonte: M. Raphael; B. Maria. 2026.

</center>


## Bibliografia


> FARIA, Rodrigo Dias. Gerenciamento de riscos de projetos com PMBOK. 2013. Trabalho de conclusão de curso (Curso Superior de Tecnologia em Segurança da Informação) — Faculdade de Tecnologia de Americana, Americana, SP, 2013. Disponível em: https://ric.cps.sp.gov.br/bitstream/123456789/1186/1/20131S_FARIARodrigoDias_CD1547.pdf. Acesso em: 8 set. 2026.

> WIKIBOOKS. Project Management/PMBOK/Risk Management. [S. l.], [s. d.]. Disponível em: https://en.wikibooks.org/wiki/Project_Management/PMBOK/Risk_Management. Acesso em: 8 set. 2026.

> MAXIMIANO, Antonio C. Amaru. Administração de projetos: como transformar ideias em resultados. 3. ed. São Paulo: Atlas, 2008.


## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 09/09/2026 | Planejamento + Responsabilização + Dados levados em conta + EAR + ishikawa + riscos | [Maria Barbosa](https://gitlab.com/m4dud01) e [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) |   |
| 0.2 | 11/09/2026 | Atualização da identificação + Ishikawa + matriz de probabilidade e impacto | [Maria Barbosa](https://gitlab.com/m4dud01) e [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) |   |
| 1.0 | 13/09/2026 | correções + adicionamento de riscos | [Maria Barbosa](https://gitlab.com/m4dud01) e [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) |   |
