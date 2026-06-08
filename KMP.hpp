#ifndef KMP_HPP
#define KMP_HPP

#include <string>
#include <vector>

// Calcula o array de Prefixos e Sufixos (LPS)
inline std::vector<int> calcularLPS(const std::string& padrao) {
    int tamanho = padrao.length();
    std::vector<int> lps(tamanho, 0);
    int comprimento = 0;
    int indice = 1;
    
    while (indice < tamanho) {
        if (padrao[indice] == padrao[comprimento]) {
            comprimento++;
            lps[indice] = comprimento;
            indice++;
        } else {
            if (comprimento != 0) {
                comprimento = lps[comprimento - 1];
            } else {
                lps[indice] = 0;
                indice++;
            }
        }
    }
    return lps;
}

// Algoritmo principal de busca KMP
inline std::vector<int> buscarKMP(const std::string& texto, const std::string& padrao) {
    std::vector<int> ocorrencias;
    int tamanhoTexto = texto.length();
    int tamanhoPadrao = padrao.length();
    
    if (tamanhoPadrao == 0) return ocorrencias;
    
    std::vector<int> lps = calcularLPS(padrao);
    int i = 0; // índice para texto
    int j = 0; // índice para padrão
    
    while (i < tamanhoTexto) {
        if (padrao[j] == texto[i]) {
            i++;
            j++;
        }
        
        if (j == tamanhoPadrao) {
            ocorrencias.push_back(i - j); // Salva a posição exata onde encontrou
            j = lps[j - 1];
        } else if (i < tamanhoTexto && padrao[j] != texto[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    
    return ocorrencias;
}

#endif