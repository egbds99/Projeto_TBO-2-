# Text Miner - Análise e Mineração de Textos (Combo B)

**Autores:** Gustavo e Emilly
**Disciplina:** Estrutura de Dados
**Professor:** Tadeu

## 📌 Sobre o Projeto
O Text Miner é um sistema desenvolvido em C++ puro (bare-metal) focado em alta performance e gerenciamento otimizado de memória. Ele aplica algoritmos avançados de estruturas de dados para realizar buscas exatas, buscas com padrões flexíveis e correção ortográfica automatizada baseada em cruzamento de dados.

## 🚀 Tarefas Implementadas (Combo B)
O projeto atende rigorosamente às seguintes especificações exigidas:
* **Tarefa 1 (Obrigatória):** Busca exata de palavras utilizando o algoritmo Knuth-Morris-Pratt (KMP), com complexidade de tempo linear e tratamento *case-insensitive*.
* **Tarefa 2:** Busca flexível utilizando o caractere curinga (`*`) para encontrar padrões incompletos.
* **Tarefa 5:** Marcação de erros ortográficos em tempo $O(1)$ utilizando um Dicionário baseado em Tabela Hash construída do zero (Algoritmo DJB2 e encadeamento separado).
* **Tarefa 6:** Sistema inteligente de sugestão de palavras para erros ortográficos utilizando a Distância de Levenshtein (Programação Dinâmica).

## 🛠️ Estrutura de Arquivos
* `main.cpp`: Orquestrador principal e interface de usuário.
* `Leitor.hpp`: Módulo de leitura rápida de arquivos em buffer $O(N)$.
* `KMP.hpp`: Lógica matemática do algoritmo Knuth-Morris-Pratt.
* `Curinga.hpp`: Algoritmo de varredura flexível.
* `Dicionario.hpp`: Estrutura de Tabela Hash e carregamento de base de dados.
* `Algoritmos.hpp`: Motor de cálculo da matriz de Levenshtein.
* `texto_exemplo.txt`: Arquivo de texto base para testes de leitura.
* `dicionario.txt`: Base de dados contendo as palavras válidas da língua.

## ⚙️ Como Compilar e Executar
Certifique-se de que todos os arquivos `.cpp`, `.hpp` e `.txt` estão no mesmo diretório.

1. **Compilação via Terminal:**
   ```bash
   g++ main.cpp -o mineratexto
