# Modelo de acompanhamento semanal

<!--
Como usar:
1. Copie este arquivo para docs/qualidade/acompanhamento-AAAA-MM-DD-a-DD.md.
2. Preencha os campos entre colchetes.
3. Mantenha o planejamento original e registre mudanças na seção de desvios.
4. Publique apenas a versão consolidada e revisada.
-->

## Identificação

| Campo | Preenchimento |
| --- | --- |
| Período | [DD/MM/AAAA] a [DD/MM/AAAA] |
| Data de corte | [DD/MM/AAAA] |
| Objetivo da semana | [Resultado esperado para o período] |
| Responsável pela consolidação | [Nome] |
| Status geral | [No prazo / Atenção / Em atraso] |

O status geral deve seguir estes critérios:

- **No prazo:** nenhuma tarefa crítica está atrasada.
- **Atenção:** existe tarefa crítica parcial ou risco alto aberto.
- **Em atraso:** existe tarefa crítica não concluída bloqueando outra frente ou a entrega.

## Critérios de status das tarefas

| Status | Critério |
| --- | --- |
| Concluída | Finalizada e com evidência verificável. |
| Parcial | Iniciada, mas com parte do resultado pendente. |
| Não iniciada | Sem execução até a data de corte. |
| Replanejada | Transferida, com nova data e justificativa registradas. |
| Cancelada | Deixou de ser necessária, com decisão registrada. |
| Não prevista | Fora do planejamento, mas necessária durante a semana. |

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

O percentual considera apenas as tarefas originalmente planejadas. As tarefas não previstas não entram no cálculo.

| Frente | Responsável | Concluídas / planejadas | Status | Próxima ação |
| --- | --- | --- | --- | --- |
| Montagem e Mecânica | [Nome] | [x/y] | [Status] | [Ação] |
| Eletrônica e Energia | [Nome] | [x/y] | [Status] | [Ação] |
| Software e Integração | [Nome] | [x/y] | [Status] | [Ação] |
| Compras e Logística | [Nome] | [x/y] | [Status] | [Ação] |
| Qualidade e Documentação | [Nome] | [x/y] | [Status] | [Ação] |

## Acompanhamento por frente

<!--
Copie esta seção para cada frente.
Use IDs curtos e únicos, como MEC-01, ELE-01, SW-01, LOG-01 e DOC-01.
Quando houver issue no GitLab, inclua também o número da issue.
-->

### [Nome da frente]

**Responsável:** [Nome]

| ID | Prazo | Planejado | Realizado | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- |
| [SW-01 / #12] | [DD/MM] | [Entrega verificável] | [Resultado obtido] | [Status] | [Issue, MR, commit ou caminho em `docs/`] | [Causa, impacto ou decisão] |

O campo **Planejado** não deve ser sobrescrito quando a tarefa mudar. Registre a alteração na seção seguinte.

## Desvios e decisões da semana

| ID | Data | Desvio ou decisão | Motivo | Impacto | Tarefas afetadas | Responsável | Evidência |
| --- | --- | --- | --- | --- | --- | --- | --- |
| [D-01] | [DD/MM] | [Alteração realizada] | [Justificativa] | [Prazo / Escopo / Custo / Qualidade] | [IDs] | [Nome] | [Issue, ata ou documento] |

## Fechamento semanal

### Principais conquistas

- [Resultado concluído e sua contribuição para a entrega final]

### Lições aprendidas

- [O que funcionou, o que não funcionou e o que deve mudar]

### Pendências e plano da próxima semana

| ID | Pendência ou nova tarefa | Origem | Responsável | Nova data | Critério de conclusão |
| --- | --- | --- | --- | --- | --- |
| [SW-05] | [Tarefa] | [Parcial / Não iniciada / Risco / Nova] | [Nome] | [DD/MM] | [Resultado ou evidência esperada] |

### Riscos e pontos de atenção

Use o ID do registro geral de riscos quando ele já existir.

| ID | Risco | Probabilidade | Impacto | Resposta planejada | Responsável | Situação |
| --- | --- | --- | --- | --- | --- | --- |
| [R-01] | [Descrição] | [Baixa / Média / Alta] | [Baixo / Médio / Alto] | [Mitigar / Evitar / Aceitar / Transferir] | [Nome] | [Aberto / Mitigado / Ocorrido] |

## Verificação de qualidade

- [ ] Todas as frentes informaram o realizado até a data de corte.
- [ ] Os status estão coerentes com os resultados descritos.
- [ ] As tarefas concluídas possuem evidências acessíveis.
- [ ] Os indicadores do resumo correspondem às tabelas das frentes.
- [ ] As pendências possuem responsável, nova data e critério de conclusão.
- [ ] Os riscos anteriores foram reavaliados.
- [ ] Links e imagens foram conferidos no `mkdocs serve`.
- [ ] O site foi gerado com `mkdocs build --strict` sem erros.
- [ ] O texto não contém comentários internos ou informações sem confirmação.

## Registro do documento

| Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- |
| [DD/MM/AAAA] | Consolidação do acompanhamento semanal | [Nome] | [Nome] |
