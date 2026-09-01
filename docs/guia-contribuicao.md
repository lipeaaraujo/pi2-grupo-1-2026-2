# Guia de contribuição

Este documento padroniza as contribuições do projeto, incluindo a criação de branches, commits e merge requests.

## Como contribuir?

Antes de começar, clone o repositório:

```bash
git clone git@gitlab.com:unb-esw/fga-pi2/semestre-2026-02/grupo-01/software.git
cd software
```

Cada modificação deve ser desenvolvida em uma branch própria. Ao concluir o trabalho, abra uma **merge request** para a branch `main`. A alteração só deve ser integrada após revisão e aprovação.

```text
branch de trabalho → commits → merge request → revisão → main
```

## Padrão de criação de branch

```text
<tipo>/<descricao-curta>
```

Utilize um tipo que represente a mudança, seguido de uma descrição curta em letras minúsculas e separada por hífens.

Exemplo:

- `docs/adiciona-modelagem`
- `fix/corrige-navegacao`
- `feat/adiciona-diagrama`

Os tipos mais comuns são `feat`, `fix`, `docs`, `refactor`, `test` e `chore`.

## Padrão de commit

```text
<tipo>: <mensagem>
```

Use o mesmo conjunto de tipos das branches e escreva uma mensagem curta e objetiva. Quando o trabalho tiver mais de um autor, adicione os campos `Co-authored-by` após uma linha em branco.

Exemplo:

```text
docs: adiciona página de modelagem

Co-authored-by: Nome do Integrante <email-do-integrante>
```

Consulte a [lista de mensagens de coautoria](../coautoria.md) para copiar os dados dos integrantes.

## Padrão de merge request

O título deve resumir a alteração e, quando aplicável, incluir o número da issue.

Use o seguinte modelo na descrição:

```markdown
### Descrição

Descreva objetivamente o que foi adicionado ou modificado.

### Motivação e contexto

Explique por que a mudança foi necessária e em qual contexto ela será utilizada.

### Como validar

Liste os passos necessários para revisar e validar a alteração.
```

Antes de solicitar revisão:

- Revise o próprio diff.
- Verifique se a documentação compila sem erros.
- Confirme que os arquivos modificados pertencem ao escopo da tarefa.
- Vincule a issue correspondente, quando existir.

## Histórico de versão

| Data | Versão | Descrição | Autor |
| --- | --- | --- | --- |
| 01/09/2026 | 1.0 | Criação do guia de contribuição | [Felipe Amorim](https://gitlab.com/lipeaaraujo) |
