# Cronograma de Desenvolvimento — Projeto Integrador 2

## Desafio: Sumô de Robôs

**Período:** 12/09/2026 a 14/12/2026  
**Disciplina:** Projeto Integrador 2 — FGA/UnB  
**Equipe:** Grupo 01

---

## 1. Objetivo

Este cronograma organiza as atividades necessárias para o desenvolvimento do robô de Sumô, considerando:

- o Plano de Ensino de Projeto Integrador 2;
- as regras oficiais do Desafio de Sumô de Robôs;
- os Pontos de Controle PC1, PC2 e PC3;
- a integração entre os subsistemas de:
  - Mecânica;
  - Eletrônica;
  - Software;
- documentação e versionamento no GitLab;
- testes e validação;
- apresentação e entrega final do projeto.

O desenvolvimento será dividido nas seguintes macrofases:

1. Problematização;
2. Concepção e detalhamento da solução;
3. Projeto e construção dos subsistemas;
4. Integração;
5. Validação;
6. Finalização e documentação.

---

# 2. Cronograma Geral

| Data / Período | Evento | Atividades | Entregável |
|---|---|---|---|
| **12/09 – 14/09** | Preparação imediata para PC1 | Refinamento dos requisitos, definição da arquitetura, divisão de responsabilidades, WBS, riscos, cronograma e BOM preliminar | Relatório PC1, arquitetura preliminar e planejamento |
| **14/09** | Prazo de relatório PC1 | Finalização e submissão do relatório, caso a apresentação seja em 18/09 | Relatório PC1 |
| **16/09 ou 18/09** | **PC1** | Apresentação do entendimento do problema, concepção da solução e planejamento | Apresentação PC1 + feedback da banca |
| **19/09 – 25/09** | Freeze da arquitetura v1 | Definição da estratégia mecânica, elétrica e de software | Arquitetura v1 |
| **19/09 – 27/09** | Aquisição de componentes | Compra de motores, drivers, sensores, bateria, rodas, materiais estruturais e conectores | BOM atualizada e componentes adquiridos |
| **26/09 – 04/10** | Desenvolvimento dos subsistemas | Construção inicial de mecânica, eletrônica e software | Protótipos individuais |
| **05/10 – 11/10** | Validação de subsistemas | Testes individuais de motores, sensores, estrutura, potência e controle | Relatórios de testes |
| **12/10 – 16/10** | Integração v1 | Primeira integração entre mecânica, eletrônica e software | Protótipo autônomo inicial |
| **17/10 ou 19/10** | Entrega do relatório PC2 | Atualização da documentação e resultados dos subsistemas | Relatório PC2 |
| **17/10 – 20/10** | Preparação PC2 | Testes e preparação da demonstração | Protótipo funcional |
| **21/10 ou 23/10** | **PC2** | Demonstração dos subsistemas e resultados da fase de construção | Apresentação PC2 |
| **24/10 – 31/10** | Correções pós-PC2 | Correção dos problemas identificados pela banca | Versão v2 dos subsistemas |
| **01/11 – 08/11** | Integração v2 | Integração definitiva e implementação da estratégia de combate | Robô integrado |
| **09/11 – 15/11** | Campanha de testes | Testes sistemáticos de autonomia, borda, movimentação, segurança e combate | Evidências de teste |
| **16/11 – 18/11** | Auditoria de conformidade | Verificação de regras, massa, dimensões e segurança | Checklist de conformidade |
| **19/11 – 22/11** | Testes de competição | Simulação de rounds completos e ajuste de estratégia | Estratégia final |
| **19/11 – 24/11** | Documentação PC3 | Atualização dos documentos técnicos e evidências | Documentação quase final |
| **21/11 – 24/11** | Material de apresentação | Criação de slides, banner e vídeo | Material de divulgação |
| **23/11 – 24/11** | Code Freeze RC1 | Congelamento da arquitetura e funcionalidades | Release Candidate |
| **25/11 ou 27/11** | **PC3** | Demonstração do protótipo integrado e documentação | Apresentação PC3 |
| **28/11 – 01/12** | Correções finais | Resolução dos problemas encontrados no PC3 | Release Candidate final |
| **02/12** | Reapresentação PC3 | Reapresentação, caso autorizada pela banca | Protótipo corrigido |
| **02/12** | **FTI/FGA** | Apresentação pública do projeto | Protótipo + apresentação + banner |
| **03/12** | Release final | Congelamento definitivo do projeto | `v1.0-final` |
| **04/12** | **Documentação final** | Entrega oficial da documentação | Documentação completa |
| **05/12 – 07/12** | Organização do repositório | Limpeza de branches, issues, documentação e arquivos | Repositório final |
| **08/12 – 11/12** | Pós-projeto | Retrospectiva, custos finais e lições aprendidas | Relatório de retrospectiva |
| **12/12 – 14/12** | Encerramento | Backup, inventário e arquivamento | Projeto encerrado |
/// caption | <
**Tabela 1** — Cronograma geral
///

---

# 3. Marcos do Projeto

## Marco 1 — PC1

**Data:** 16/09 ou 18/09

### Objetivos

- compreender completamente o problema;
- identificar os requisitos do desafio;
- definir a arquitetura inicial;
- dividir os subsistemas;
- definir responsabilidades;
- elaborar cronograma;
- elaborar WBS;
- identificar riscos;
- criar BOM preliminar;
- preparar concepção mecânica;
- preparar concepção elétrica;
- preparar concepção de software.

### Entregáveis

- [ ] Relatório PC1;
- [ ] apresentação PC1;
- [ ] matriz de requisitos;
- [ ] arquitetura geral do sistema;
- [ ] WBS;
- [ ] cronograma;
- [ ] matriz de riscos;
- [ ] BOM preliminar;
- [ ] CAD conceitual;
- [ ] diagrama elétrico preliminar;
- [ ] arquitetura de software;
- [ ] máquina de estados preliminar.

---

# 4. Arquitetura do Projeto

O projeto deverá ser dividido em pelo menos três subsistemas principais.

## 4.1 Mecânica

Responsável por:

- estrutura;
- chassi;
- rodas;
- sistema de tração;
- alinhamento dos eixos;
- fixação dos componentes;
- proteção física;
- mecanismo de ataque;
- aderência ao solo;
- resistência a impactos.

### Requisitos principais

- [ ] Massa total menor ou igual a **3 kg**;
- [ ] dimensões iniciais máximas de **20 cm × 20 cm**;
- [ ] estrutura resistente a impactos;
- [ ] alinhamento adequado dos eixos;
- [ ] nenhum componente crítico solto;
- [ ] nenhuma peça perigosa;
- [ ] nenhuma peça capaz de danificar a arena;
- [ ] eventuais mecanismos expansíveis não podem separar o robô em múltiplas partes.

---

## 4.2 Eletrônica

Responsável por:

- alimentação;
- distribuição de potência;
- bateria;
- drivers;
- microcontrolador;
- sensores;
- LEDs;
- proteção elétrica;
- cabeamento;
- conectores;
- chave de emergência.

### Requisitos principais

- [ ] Autonomia mínima de **5 minutos** em operação plena;
- [ ] utilização de fusíveis ou proteção contra sobrecorrente;
- [ ] proteção adequada da bateria;
- [ ] `kill switch` mecânico de fácil acesso;
- [ ] nenhuma protoboard no robô final;
- [ ] nenhuma conexão elétrica temporária;
- [ ] nenhuma fiação solta;
- [ ] conexões soldadas ou utilizando conectores adequados;
- [ ] componentes eletrônicos devidamente fixados.

---

## 4.3 Software

Responsável por:

- controle dos motores;
- sensores;
- estratégia de movimentação;
- estratégia de combate;
- detecção de limites;
- temporização;
- tratamento de falhas;
- máquina de estados;
- controle dos LEDs.

## Estratégias possíveis

-   sensores de distância;
    
-   sensores ópticos;
    
-   LiDAR;
    
-   temporização;
    
-   odometria;
    
-   controle de trajetória;
    
-   estratégia pré-programada;
    
-   combinação de múltiplas estratégias.

----------

# 5. Planejamento por Semana

## Semana 1 — 12/09 a 18/09

### Gestão

-   Definir responsáveis;
    
-   criar backlog;
    
-   montar WBS;
    
-   finalizar cronograma;
    
-   criar matriz de riscos;
    
-   preparar PC1.
    

### Mecânica

-   Definir tipo de tração;
    
-   selecionar motores;
    
-   definir rodas;
    
-   criar CAD conceitual;
    
-   estimar massa.
    

### Eletrônica

-   Escolher microcontrolador;
    
-   escolher drivers;
    
-   definir bateria;
    
-   definir sensores;
    
-   criar arquitetura elétrica preliminar.
    

### Software

-   Criar máquina de estados;
    
-   definir arquitetura;
    
-   definir interfaces entre módulos;
    
-   definir estratégia inicial.
    

### Marco

**PC1 — 16/09 ou 18/09**

----------

## Semana 2 — 19/09 a 25/09

-   Incorporar feedback do PC1;
    
-   congelar arquitetura v1;
    
-   finalizar BOM;
    
-   comprar componentes;
    
-   iniciar CAD detalhado;
    
-   iniciar esquemático;
    
-   desenvolver drivers básicos.
    

----------

## Semana 3 — 26/09 a 02/10

### Mecânica

-   Fabricar estrutura;
    
-   fabricar suportes;
    
-   montar motores;
    
-   validar alinhamento.
    

### Eletrônica

-   testar alimentação;
    
-   testar drivers;
    
-   testar sensores;
    
-   testar microcontrolador.
    

### Software

-   controle de motores;
    
-   leitura de sensores;
    
-   temporização;
    
-   controle dos LEDs.
    

----------

## Semana 4 — 03/10 a 09/10

-   Testar motores em carga;
    
-   testar corrente;
    
-   testar autonomia;
    
-   testar movimentação;
    
-   testar sensores;
    
-   testar estrutura;
    
-   registrar evidências.
    

----------

## Semana 5 — 10/10 a 16/10

### Integração v1

-   Integrar eletrônica ao chassi;
    
-   integrar software;
    
-   implementar `START_DELAY`;
    
-   implementar LEDs;
    
-   implementar comportamento autônomo inicial;
    
-   iniciar estratégia de borda.
    

----------

## Semana 6 — 17/10 a 23/10

### PC2

-   Finalizar relatório;
    
-   preparar apresentação;
    
-   demonstrar mecânica;
    
-   demonstrar eletrônica;
    
-   demonstrar software;
    
-   demonstrar protótipo integrado.
    

**PC2 — 21/10 ou 23/10**

----------

## Semana 7 — 24/10 a 31/10

### Correções

-   Aplicar feedback do PC2;
    
-   melhorar chassi;
    
-   reorganizar cabeamento;
    
-   substituir conexões temporárias;
    
-   revisar arquitetura;
    
-   corrigir software.
    

----------

## Semana 8 — 01/11 a 08/11

### Integração v2

-   Implementar busca;
    
-   implementar ataque;
    
-   implementar prevenção de parede;
    
-   implementar recuperação;
    
-   implementar `failsafe`;
    
-   testar máquina de estados completa.
    

----------

## Semana 9 — 09/11 a 15/11

### Campanha de testes

Realizar múltiplas execuções dos seguintes testes:

-   inicialização;
    
-   espera de 5 segundos;
    
-   movimentação;
    
-   borda;
    
-   ataque;
    
-   recuperação;
    
-   bateria;
    
-   corrente;
    
-   impacto;
    
-   reset;
    
-   queda de energia;
    
-   sensor inválido.
    

Registrar:

-   número de testes;
    
-   número de sucessos;
    
-   número de falhas;
    
-   causa das falhas;
    
-   correção aplicada.
    

----------

## Semana 10 — 16/11 a 22/11

### Validação de regras

-   Massa ≤ 3 kg;
    
-   dimensões ≤ 20 × 20 cm;
    
-   autonomia ≥ 5 min;
    
-   kill switch;
    
-   fusível;
    
-   bateria protegida;
    
-   sem protoboard;
    
-   sem fios soltos;
    
-   sem comunicação externa;
    
-   LEDs funcionando;
    
-   temporização correta;
    
-   estratégia de borda validada;
    
-   nenhuma estrutura perigosa.
    

### Testes de competição

-   Simular rounds completos;
    
-   testar contra obstáculos;
    
-   testar contra outro robô, se disponível;
    
-   ajustar velocidades;
    
-   ajustar estratégia.
    

----------

## Semana 11 — 23/11 a 29/11

### PC3

-   Code Freeze;
    
-   finalizar apresentação;
    
-   finalizar documentação;
    
-   executar teste completo;
    
-   demonstrar protótipo integrado.
    

**PC3 — 25/11 ou 27/11**

----------

## Semana 12 — 30/11 a 06/12

### Finalização

-   corrigir problemas críticos;
    
-   reapresentar PC3, se necessário;
    
-   participar da FTI/FGA;
    
-   gerar release final;
    
-   entregar documentação final.
    

### Datas importantes

-   **02/12 — Reapresentação PC3**
    
-   **02/12 — FTI/FGA**
    
-   **04/12 — Documentação final**
    

----------

## Semana 13 — 07/12 a 14/12

### Encerramento

-   Organizar GitLab;
    
-   fechar issues;
    
-   revisar Merge Requests;
    
-   remover arquivos temporários;
    
-   revisar README;
    
-   registrar custos finais;
    
-   registrar resultados;
    
-   registrar lições aprendidas;
    
-   fazer backup;
    
-   criar inventário;
    
-   arquivar documentação.
    

----------

# 6. Milestones no GitLab

Sugestão de milestones:

## M1 — PC1

**Prazo:** 18/09/2026

-   requisitos;
    
-   planejamento;
    
-   arquitetura;
    
-   cronograma;
    
-   WBS;
    
-   riscos.
    

----------

## M2 — Protótipos de Subsistemas

**Prazo:** 11/10/2026

-   mecânica;
    
-   eletrônica;
    
-   drivers;
    
-   sensores;
    
-   controle inicial.
    

----------

## M3 — PC2

**Prazo:** 23/10/2026

-   subsistemas funcionando;
    
-   integração preliminar;
    
-   relatório;
    
-   apresentação.
    

----------

## M4 — Integração Completa

**Prazo:** 15/11/2026

-   mecânica + eletrônica + software;
    
-   máquina de estados;
    
-   estratégia de combate;
    
-   estratégia de borda.
    

----------

## M5 — PC3

**Prazo:** 27/11/2026

-   protótipo completo;
    
-   testes;
    
-   documentação;
    
-   apresentação.
    

----------

## M6 — Release Final

**Prazo:** 04/12/2026

-   documentação final;
    
-   código final;
    
-   CAD final;
    
-   esquemáticos;
    
-   evidências de testes;
    
-   vídeo;
    
-   banner.
    

----------

## M7 — Encerramento

**Prazo:** 14/12/2026

-   organização final;
    
-   retrospectiva;
    
-   inventário;
    
-   backup;
    
-   arquivamento.
    

----------

# 7. Checklist Final do Robô

## Mecânica

-   Massa ≤ 3000 g;
    
-   cabe em 20 × 20 cm;
    
-   estrutura rígida;
    
-   motores alinhados;
    
-   componentes bem fixados;
    
-   nenhuma peça perigosa;
    
-   nenhuma peça capaz de danificar a arena.
    

## Eletrônica

-   Autonomia ≥ 5 minutos;
    
-   fusível;
    
-   kill switch;
    
-   bateria protegida;
    
-   conexões fixas;
    
-   ausência de protoboard;
    
-   ausência de fios soltos.
    

## Software

-   Operação autônoma;
    
-   Start Delay = 5 ± 0,2 s;
    
-   LED vermelho durante espera;
    
-   LED verde durante combate;
    
-   busca funcional;
    
-   ataque funcional;
    
-   detecção/prevenção de parede;
    
-   tratamento de falhas;
    
-   failsafe;
    
-   nenhuma comunicação externa durante o round.
    

## Documentação

-   README;
    
-   código-fonte;
    
-   instruções de compilação;
    
-   arquitetura;
    
-   diagramas;
    
-   CAD;
    
-   esquemáticos;
    
-   BOM;
    
-   matriz de requisitos;
    
-   matriz de riscos;
    
-   cronograma;
    
-   evidências de testes;
    
-   relatório final;
    
-   apresentação;
    
-   banner;
    
-   vídeo.
    

----------

# 8. Prioridades

A prioridade de desenvolvimento deverá seguir aproximadamente:

1. Segurança
2. Conformidade com as regras
3. Evitar colisão com a parede
4. Movimentação confiável
5. Sistema elétrico confiável
6. Execução autônoma
7. Estratégia de combate
8. Otimização de desempenho

A estratégia de ataque não deve ser priorizada sobre a confiabilidade básica do robô.

Um robô simples que permaneça dentro da arena e opere de maneira previsível é preferível a uma estratégia sofisticada que apresente baixa confiabilidade.

----------

# 9. Releases sugeridas


v0.1-concept
v0.2-subsystems
v0.3-integration
v0.4-pc2
v0.5-autonomous
v0.6-combat
v0.7-testing
v0.8-pc3
v0.9-rc
v1.0-final

----------

# 10. Data final interna

Embora a documentação acadêmica final esteja prevista para **04/12/2026**, o projeto deverá permanecer organizado até:

**14/12/2026**

Esse período adicional será utilizado para:

-   organização do repositório;
    
-   fechamento das issues;
    
-   documentação das decisões;
    
-   retrospectiva;
    
-   inventário;
    
-   backup;
    
-   arquivamento final.


| Versão | Data | Descrição | Autor | Revisor |
| --- | --- | --- | --- | --- |
| 1.0 | 12/09/2026 | Criação da primeira versão do documento | DaviPierre |
| 1.1| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares
    
