# Modelo de acompanhamento semanal

<!--
Instruções de uso:
1. Copie este arquivo para docs/qualidade/acompanhamento-AAAA-MM-DD-a-DD.md.
2. Preencha os campos entre colchetes ([...]).
3. Mantenha o planejamento original e registre qualquer mudança na seção de desvios.
4. Publique apenas a versão consolidada e revisada no repositório.

Diretriz de granularidade ("Entregáveis Semanais" vs. "Diário de Bordo"):
- Este documento no GitLab/MkDocs consolida pacotes de trabalho da semana (entregáveis macro com IDs únicos como MEC-01, SW-01).
- Anotações diárias de bancada, atas informais e logs de testes hora a hora devem ser mantidos no Google Docs ou bloco de anotações da equipe, sendo apenas sintetizados aqui para manter o histórico do repositório limpo e executivo.

Diretriz de governança técnica:
- Alterações em arquitetura, requisitos de projeto, dimensionamento, pinagem de hardware ou lógica de controle NÃO devem ser executadas com base em conversas informais ou boatos.
- Qualquer alteração necessita de alinhamento formal e aprovação do líder da frente afetada ou da coordenação técnica, devendo ser registrada na tabela de "Desvios e decisões da semana" (campo "Aprovado por").

Padrão de imagens e evidências visuais:
- Diretório de armazenamento: docs/assets/acompanhamento/AAAA-MM-DD-a-DD/ (espelhando a data do documento, ex.: docs/assets/acompanhamento/2026-10-23-a-31/).
- Nomenclatura dos arquivos: [frente]-[descricao-curta].[ext] (ex.: ele-conversor-12v.jpg, mec-chassi-dobra.jpg, sw-dashboard.png).
- NÃO insira imagens diretamente em células de tabelas Markdown (isso quebra a largura das colunas e a responsividade no MkDocs). Utilize links na coluna "Evidência" (ex.: [Figura 1](#fig-mec-01)) apontando para a subseção de evidências visuais da respectiva frente.
- Todas as fotos devem conter legendas descritivas informando o que está sendo demonstrado, a data e os componentes visíveis.
- Otimize o tamanho e peso das fotos antes de enviar para o repositório Git.
-->

## Identificação

| Campo | Preenchimento |
| --- | --- |
| Período | [DD/MM/AAAA] a [DD/MM/AAAA] |
| Objetivo da semana | [Resultado esperado para o período] |
| Responsável pela consolidação | [Nome] |
| Status geral | [No prazo / Atenção / Em atraso] |

O status geral deve seguir estes critérios:

- **No prazo:** nenhuma tarefa crítica está atrasada.
- **Atenção:** existe tarefa crítica parcial ou risco alto aberto sem plano de mitigação imediato.
- **Em atraso:** existe tarefa crítica não concluída bloqueando outra frente ou a entrega do projeto.

## Critérios de status das tarefas

| Status | Critério |
| --- | --- |
| Concluída | Finalizada e com evidência verificável. |
| Parcial | Iniciada, mas com parte do resultado pendente. |
| Não iniciada | Sem execução até o término do período. |
| Replanejada | Transferida para outra data, com justificativa registrada. |
| Cancelada | Deixou de ser necessária, com decisão técnica registrada. |
| Não prevista | Fora do planejamento original, mas executada durante a semana. |

## Resumo executivo

| Indicador | Quantidade |
| --- | --- |
| Tarefas originalmente planejadas | [n] |
| Concluídas | [n] |
| Parciais | [n] |
| Não iniciadas | [n] |
| Replanejadas ou canceladas | [n] |
| Não previstas | [n] |
| Cumprimento do planejado | [n concluídas / n planejadas = %] |

*Nota: O percentual considera apenas as tarefas originalmente planejadas. Tarefas não previstas não entram no denominador do cálculo.*

| Frente | Responsável | Concluídas / planejadas | Status | Próxima ação |
| --- | --- | --- | --- | --- |
| Montagem e Mecânica | [Nome] | [x/y] | [Status] | [Ação] |
| Eletrônica e Energia | [Nome] | [x/y] | [Status] | [Ação] |
| Software e Integração | [Nome] | [x/y] | [Status] | [Ação] |
| Compras e Logística | [Nome] | [x/y] | [Status] | [Ação] |
| Qualidade e Documentação | [Nome] | [x/y] | [Status] | [Ação] |

### Bloqueios e dependências ativas

<!--
Preencha quando houver impedimentos cruzados ou dependência de insumos externos que travem o avanço de uma frente.
Exemplo: Falha de fabricação mecânica bloqueando a fixação física da eletrônica e testes de firmware de software.
Caso não haja impedimentos no período, indique: "Nenhum bloqueio ativo no período."
-->

| Frente impactada | Bloqueada por | Descrição do bloqueio | Ação necessária para desbloqueio | Responsável pelo desbloqueio | Previsão |
| --- | --- | --- | --- | --- | --- |
| [Software] | [Mecânica / Eletrônica] | [Sem robô montado para testar acionamento e pinagem] | [Concluir montagem inferior e fixação da placa] | [Samuel / Marcos] | [DD/MM] |

## Acompanhamento por frente

<!--
Copie o bloco abaixo para cada uma das frentes do projeto:
- Montagem e Mecânica
- Eletrônica e Energia
- Software e Integração
- Compras e Logística
- Qualidade e Documentação

Regras de preenchimento:
- IDs curtos e únicos: MEC-01, ELE-01, SW-01, LOG-01, DOC-01 (acrescente o número da Issue do GitLab quando houver).
- Coluna Executor(es): informe quem efetivamente executou a tarefa ou atuou em pareamento.
- Nunca sobrescreva o campo "Planejado" ao alterar escopo; registre a justificativa em "Desvios e decisões".
- Na coluna "Evidência", referencie commits, issues, docs ou âncoras para a subseção de evidências visuais ([Figura 1](#fig-id)).
-->

### [Nome da frente]

**Responsável pela frente:** [Nome]

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| [MEC-01 / #12] | [DD/MM] | [Entrega verificável] | [Resultado obtido] | [Nome 1, Nome 2] | [Status] | [Commit / Doc / [Figura 1](#fig-mec-01)] | [Contexto ou notas] |

#### Evidências visuais da frente (opcional)

<!--
Subseção destinada a registros fotográficos de bancada, montagens, protótipos, esquemáticos e medições.
Mantenha imagens fora de tabelas para preservar a formatação responsiva no MkDocs.
-->

<figure id="fig-mec-01">
  <img src="../../assets/acompanhamento/AAAA-MM-DD-a-DD/[frente]-[descricao-curta].jpg" alt="[Descrição acessível do que é exibido na imagem]" width="600">
  <figcaption><em>Figura 1: [Legenda técnica descritiva detalhando o sistema, componentes visíveis, contexto e data (DD/MM)].</em></figcaption>
</figure>

### Compras e Logística (seção específica)

**Responsável pela frente:** [Nome]

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| [LOG-01] | [DD/MM] | [Cotação e compra de componentes] | [Itens adquiridos] | [Nome] | [Status] | [Planilha / Recibos] | [Prazos de entrega] |

#### Aquisições e entregas de materiais

<!--
Registro de compras rápidas, insumos de bancada, serviços locais (usinagem, corte) e reembolsos da semana.
Mantenha os comprovantes e notas digitalizados e vinculados na coluna Evidência.
-->

| Item / Serviço | Fornecedor | Custo (R$) | Data compra | Data chegada | Responsável | Evidência (Nota / Comprovante) |
| --- | --- | --- | --- | --- | --- | --- |
| [Conversor 12V->5V] | [Loja Automotiva / Dr. Eletrônico] | R$ [14,99] | [DD/MM] | [DD/MM] | [Nome] | [Comprovante #XX] |
| [Serviço de Usinagem da Rampa] | [Oficina / Prestador local] | R$ [150,00] | [Prev. DD/MM] | [-] | [Nome] | [Recibo #YY] |

## Desvios e decisões da semana

<!--
Utilize esta tabela para documentar formalmente qualquer alteração de requisitos, arquitetura,
substituição de componentes ou redefinição de prioridades.
A coluna "Aprovado por" é obrigatória para garantir alinhamento entre as frentes e evitar retrabalho.
-->

| ID | Data | Desvio ou decisão | Motivo | Impacto | Tarefas afetadas | Solicitado por | Aprovado por | Evidência |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| [D-01] | [DD/MM] | [Alteração de escopo, componente ou requisito] | [Justificativa técnica ou restrição física] | [Prazo / Escopo / Custo / Qualidade] | [IDs das tarefas] | [Nome do solicitante] | [Líder de Frente / Coordenação] | [Issue, ata ou mensagem registrada] |

## Fechamento semanal

### Principais conquistas

- [Resultado concluído e sua contribuição concreta para o avanço do projeto]

### Lições aprendidas

- [O que funcionou bem, o que gerou retrabalho/atraso e o que deve ser modificado nas próximas etapas]

### Pendências e plano da próxima semana

| ID | Pendência ou nova tarefa | Origem | Responsável | Nova data | Critério de conclusão |
| --- | --- | --- | --- | --- | --- |
| [SW-05] | [Descrição da tarefa] | [Parcial / Não iniciada / Risco / Nova] | [Nome] | [DD/MM] | [Resultado esperado ou evidência objetiva] |

### Riscos e pontos de atenção

<!-- Utilize o ID do registro geral de riscos do projeto quando já cadastrado -->

| ID | Risco | Probabilidade | Impacto | Resposta planejada | Responsável | Situação |
| --- | --- | --- | --- | --- | --- | --- |
| [R-01] | [Descrição do risco] | [Baixa / Média / Alta] | [Baixo / Médio / Alto] | [Mitigar / Evitar / Aceitar / Transferir] | [Nome] | [Aberto / Mitigado / Ocorrido] |

## Verificação de qualidade

Checklist pré-publicação do acompanhamento semanal:

- [ ] Todas as frentes informaram o realizado referente ao período.
- [ ] Os status das tarefas estão coerentes com os resultados descritos e critérios objetivos.
- [ ] As tarefas possuem os executores reais (e pareamentos) devidamente identificados.
- [ ] A tabela de bloqueios e dependências ativas reflete os gargalos reais entre as equipes.
- [ ] As compras, custos e serviços rápidos da semana estão lançados na tabela de aquisições com comprovantes anexados.
- [ ] Alterações de escopo, pinagem ou arquitetura possuem solicitante e aprovação formal registrada na tabela de desvios.
- [ ] As tarefas concluídas possuem evidências acessíveis (issues, commits, docs ou figuras).
- [ ] Os indicadores numéricos do resumo executivo correspondem com exatidão às tabelas das frentes.
- [ ] As pendências da próxima semana possuem responsável, prazo e critério de conclusão verificável.
- [ ] Os riscos anteriores foram reavaliados e atualizados.
- [ ] Nenhuma imagem foi inserida diretamente dentro de células de tabela (utilizou-se âncora para a subseção de evidências visuais).
- [ ] Todas as imagens possuem legendas técnicas descritivas, atributo `alt` e identificador semântico (`id`).
- [ ] Os arquivos de imagem estão alocados na pasta padronizada do período (`docs/assets/acompanhamento/AAAA-MM-DD-a-DD/`) e foram devidamente comprimidos.
- [ ] Links, âncoras e imagens foram conferidos e validados no `mkdocs serve`.
- [ ] O site compila limpo com `.venv/bin/mkdocs build` sem advertências de quebra de página.
- [ ] O documento não contém comentários de rascunho não preenchidos ou dados sem confirmação.

## Registro do documento

| Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- |
| [DD/MM/AAAA] | Consolidação do acompanhamento semanal | [Nome] | [Nome] |
