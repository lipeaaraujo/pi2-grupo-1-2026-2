---
title: Planilha de Tesouraria
---

## Introdução

Para o acompanhamento de despesas, estoque, e pagamentos à vaquinha, a equipe utilizou uma planilha pelo Google Sheets ao longo do semestre, acessível a todos os integrantes do grupo. Por ela foi possível registrar despesas, acompanhar dívidas individuais e movimentação da verba do grupo. Um template para essa planilha pode ser acessado em [https://docs.google.com/spreadsheets/d/1he7vv9QAUrh6G4PF8HUG9g6H2JC1aIxuiYlH95J6PKo/edit?usp=sharing](https://docs.google.com/spreadsheets/d/1he7vv9QAUrh6G4PF8HUG9g6H2JC1aIxuiYlH95J6PKo/edit?usp=sharing).

![Visão geral](../assets/tesouraria/geral.png)

## Descrição

### Funcionalidades

1. **Vaquinha do grupo**: Valores de gastos são divididos igualmente à todos os integrantes. Valor de dívida/créditor são dispostos ao lado de seu nome.
2. **Rastreamento de estoque**: Planilha para controle dos componentes em estoque.
3. **Acompanhamento de despesas**: Tabela para acompanhar todas as despesas realizadas. Com data, responsável, descrição e valor
4. **Previsão de despesas**: Tabela para acompanhar despesas previstas. Estas permitem ver valores estimados na aba geral.
5. **Contribuição de membros**: Valores de contribuição de membros podem ser alterados por meio de pagamentos à caixa, ou automaticamente quando o membro realiza uma despesa.
6. **Caixa**: Valor disponível na caixa que pode ser distribuido a membros.
7. **Saídas da caixa**: Tabela para acompanhar sempre que um valor sai da caixa. Pode ser usado para ressarcir membros com crédito ou fornecer valor para uma despesa.
8. **Doações**: Valores de contribuição opcional de membros. Descontam do total a ser dividido.

### O que a planilha não tem

Como não houveram problemas com membros saindo do projeto, ou deixando de pagar a vaquinha, não foi feita funcionalidade de ajuste dinâmico do número de membros.

### Configuração

1. Na aba geral, adicione as informações de pix da caixa/responsável pela caixa.
![Informações do pix](../assets/tesouraria/infopix.png)
2. Na aba geral, adicione os nomes de cada integrante.
![Nomes dos integrantes](../assets/tesouraria/nomes.png)
3. Na aba geral, nas fórmulas "valor por pessoa" e "valor por pessoa previsto (approx.)", substitua o denominador pelo número de integrantes.
![Número de integrantes](../assets/tesouraria/num-de-pessoas.png)
4. Nas abas "despesas" e "movimentação", adicione os nomes dos integrantes como opções dos drop-downs das colunas "responsável", "nome" e "receptor". As opções devem ser iguais aos nomes na aba geral.
![Nomes dos integrantes nos dropdowns](../assets/tesouraria/nomes-dropdown.png)
5. Adicione proteções às planilhas. Para evitar edições acidentais ou maliciosas.


## Histórico de Versões
| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 04/12/2026 | Página criada | [Laís Cecília](https://gitlab.com/laisczt) | |