# Grupo 01 — Software | Projeto Integrador 2 — 2026/2

Repositório destinado ao desenvolvimento e à documentação do **software do Grupo 01** da disciplina de **Projeto Integrador 2 (PI2)** da Faculdade do Gama — Universidade de Brasília (FGA/UnB), semestre **2026/2**.

## Sobre o projeto

Este repositório centraliza os artefatos relacionados ao desenvolvimento de software do projeto, incluindo código-fonte, documentação técnica, decisões de projeto e demais materiais necessários para o desenvolvimento e acompanhamento da solução.

### Objetivos

O desenvolvimento deste repositório tem como principais objetivos:

* desenvolver e evoluir a solução de software proposta pelo Grupo 01;
* manter a documentação técnica do projeto organizada e acessível;
* registrar decisões, requisitos, arquitetura e demais artefatos relevantes;
* facilitar a colaboração entre os integrantes da equipe;
* garantir rastreabilidade e reprodutibilidade durante o desenvolvimento do projeto;
* disponibilizar a documentação de forma contínua por meio do GitLab Pages.

## Links úteis

* **Documentação — GitLab Pages:**
  https://unb-esw.gitlab.io/fga-pi2/semestre-2026-02/grupo-01/software/

* **Repositório no GitLab:**
  https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software


## Documentação

A documentação do projeto é construída utilizando o [MkDocs](https://www.mkdocs.org/).

Os documentos são mantidos em Markdown e a configuração da documentação é definida pelo arquivo `mkdocs.yml`.

### Executando a documentação localmente

#### 1. Clone o repositório

```bash
git clone https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software.git
cd software
```

#### 2. Crie um ambiente virtual

Linux/macOS:

```bash
python3 -m venv .venv
source .venv/bin/activate
```

Windows:

```bash
python -m venv .venv
.venv\Scripts\activate
```

#### 3. Instale as dependências

Caso o projeto possua um `requirements.txt`:

```bash
pip install -r requirements.txt
```

Caso contrário, instale o MkDocs diretamente:

```bash
pip install mkdocs mkdocs-material
```

#### 4. Inicie o servidor local

```bash
mkdocs serve
```

A documentação ficará disponível em:

```text
http://127.0.0.1:8000/
```

O MkDocs acompanha alterações nos arquivos durante a execução e atualiza a página automaticamente.

### Gerando a versão estática

Para gerar os arquivos estáticos da documentação:

```bash
mkdocs build
```

Por padrão, o resultado será criado no diretório:

```text
site/
```

## Adicionando documentação

Para adicionar uma nova página à documentação:

1. Crie um arquivo `.md` dentro do diretório `docs/`.
2. Adicione a página à seção `nav` do arquivo `mkdocs.yml`, quando necessário.
3. Execute o MkDocs localmente para validar as alterações:

```bash
mkdocs serve
```


Exemplo de configuração:

```yaml
nav:
  - Início: index.md
  - Projeto:
      - Visão Geral: projeto/visao-geral.md
      - Arquitetura: projeto/arquitetura.md
```

## Publicação

A documentação é publicada utilizando **GitLab Pages**.

Alterações incorporadas à branch utilizada para deploy são processadas pelo pipeline de CI/CD configurado no repositório e disponibilizadas automaticamente no GitLab Pages.

O status dos pipelines pode ser acompanhado diretamente pela interface do GitLab.

## Projeto Integrador 2

**Universidade de Brasília — UnB**
**Faculdade do Gama — FGA**
**Projeto Integrador 2 — 2026/2**
**Grupo 01**

