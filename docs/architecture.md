### 2. `architecture.md`
Este é o documento de defesa técnica. Pode ser colocado dentro de uma pasta `/docs` ou na raiz junto com o README. Ele comprova o domínio das estruturas de dados.

```markdown
# Documentação de Arquitetura e Decisões de Engenharia
**Projeto:** Sistema de Mineração e Análise de Textos (Combo B)
**Autores:** Gustavo e Emilly
**Disciplina:** Estrutura de Dados / Prof. Tadeu

## 1. Visão Geral da Arquitetura
O sistema foi arquitetado utilizando uma abordagem modular plana (Flat Architecture) em C++ para garantir controle absoluto sobre o gerenciamento de memória e a performance dos algoritmos. As escolhas de estruturas de dados priorizaram a **Localidade de Referência (Cache-friendliness)** e a redução da complexidade de tempo assintótica.

---

## 2. Leitura de Arquivos (File I/O)
Para a carga de dados na memória principal, evitamos a abordagem ingênua de concatenação de strings via `std::getline` iterativo. 

* **Implementação:** Utilização de buffer contíguo via `std::ostringstream` e `rdbuf()`.
* **Complexidade de Tempo:** $O(N)$, onde $N$ é o número de caracteres (bytes) no arquivo.
* **Complexidade de Espaço:** $O(N)$ alocados na memória Heap.
* **Justificativa:** A concatenação iterativa em C++ forçaria múltiplas realocações de memória e cópias de dados, degradando a performance. A leitura via buffer transfere os dados para a RAM em uma única passagem (single-pass), maximizando o throughput de I/O.

---

## 3. Busca Exata de Padrões (Tarefa 1 - KMP)
* **Implementação:** Knuth-Morris-Pratt com pré-processamento do array de sufixos e prefixos (LPS - Longest Prefix Suffix).
* **Complexidade de Tempo:** $O(N + M)$, onde $N$ é o tamanho do texto e $M$ é o tamanho do padrão.
* **Complexidade de Espaço:** $O(M)$ para o array auxiliar LPS.
* **Justificativa:** O array LPS funciona como uma máquina de estados finitos que evita o retrocesso (backtracking) do cursor no texto original após uma falha de correspondência, garantindo tempo estritamente linear frente à busca ingênua $O(N \times M)$.

---

## 4. Busca com Curinga (Tarefa 2)
* **Implementação:** Busca Ingênua (Naive Search) com flexibilização de caractere `*`.
* **Complexidade de Tempo:** $O(N \times M)$ no pior cenário.
* **Justificativa:** A introdução do caractere não-determinístico `*` quebra as propriedades matemáticas restritas do array LPS. Portanto, a verificação iterativa garante a exatidão do retorno para qualquer combinação de curingas.

---

## 5. Dicionário e Marcação de Erros (Tarefa 5 - Tabela Hash)
* **Implementação:** Tabela de Espalhamento (Hash Table) própria, utilizando função DJB2 e Encadeamento Separado.
* **Complexidade de Tempo:** $O(1)$ no caso médio.
* **Complexidade de Espaço:** $O(V + K)$, onde $V$ é o tamanho do vetor base e $K$ o número de chaves.
* **Justificativa:** A função DJB2 distribui strings de forma uniforme utilizando bit-shifting rápido. Para colisões, optamos por `std::vector<std::vector<std::string>>` em vez de Listas Encadeadas Clássicas com ponteiros genéricos. A iteração sobre vetores dinâmicos alocados contiguamente reduz as falhas de cache (Cache Misses) da CPU, oferecendo performance superior.

---

## 6. Sugestões de Correção (Tarefa 6 - Levenshtein)
* **Implementação:** Algoritmo de Distância de Edição via Programação Dinâmica (Dynamic Programming).
* **Complexidade de Tempo:** $O(A \times B)$, onde $A$ e $B$ são os comprimentos das palavras.
* **Complexidade de Espaço:** $O(A \times B)$ para a matriz bidimensional.
* **Justificativa:** A memorização em matriz iterativa explora a Subestrutura Ótima do problema, calculando deterministicamente o menor custo de operações (inserção, remoção, substituição) e evitando a explosão exponencial de tempo que ocorreria em uma abordagem puramente recursiva.