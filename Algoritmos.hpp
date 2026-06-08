#ifndef ALGORITMOS_HPP
#define ALGORITMOS_HPP

#include <string>
#include <vector>
#include <algorithm> // Necessário para usar a função std::min

// Usamos 'inline' para manter a arquitetura flat sem erros de compilação
inline int calcularDistanciaLevenshtein(const std::string& palavra1, const std::string& palavra2) {
    int tamanho1 = palavra1.length();
    int tamanho2 = palavra2.length();

    // Criação da "Planilha" (Matriz 2D). 
    // O tamanho é +1 porque precisamos da linha/coluna 0 para representar a palavra vazia.
    std::vector<std::vector<int>> matriz(tamanho1 + 1, std::vector<int>(tamanho2 + 1));

    // Passo 1: Preenchendo a primeira coluna (Custo de deletar letras)
    for (int i = 0; i <= tamanho1; i++) {
        matriz[i][0] = i;
    }

    // Passo 2: Preenchendo a primeira linha (Custo de inserir letras)
    for (int j = 0; j <= tamanho2; j++) {
        matriz[0][j] = j;
    }

    // Passo 3: Preenchendo o miolo da matriz olhando para os vizinhos
    for (int i = 1; i <= tamanho1; i++) {
        for (int j = 1; j <= tamanho2; j++) {
            
            // Se as letras forem iguais, o custo é 0. Se forem diferentes, o custo é 1 (substituição).
            int custoSubstituicao = (palavra1[i - 1] == palavra2[j - 1]) ? 0 : 1;

            // A mágica: olhamos para a esquerda, para cima e para a diagonal e pegamos o menor valor!
            matriz[i][j] = std::min({
                matriz[i - 1][j] + 1,               // Custo de Remoção (Olha pra cima)
                matriz[i][j - 1] + 1,               // Custo de Inserção (Olha pra esquerda)
                matriz[i - 1][j - 1] + custoSubstituicao // Custo de Substituição/Manutenção (Olha pra diagonal)
            });
        }
    }

    // O resultado final fica na última célula da matriz (canto inferior direito)
    return matriz[tamanho1][tamanho2];
}

#endif