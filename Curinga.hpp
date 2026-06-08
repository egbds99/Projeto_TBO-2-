#ifndef CURINGA_HPP
#define CURINGA_HPP

#include <string>
#include <vector>
#include <cctype>

// Função auxiliar para verificar se o caractere bate ou se é o curinga '*'
inline bool coincideCaractere(char caractereTexto, char caracterePadrao) {
    return caracterePadrao == '*' || caractereTexto == caracterePadrao;
}

// Algoritmo de Busca com Curinga (Abordagem Ingênua)
inline std::vector<int> buscarComCuringa(const std::string& texto, const std::string& padrao) {
    std::vector<int> ocorrencias;
    int tamanhoTexto = texto.length();
    int tamanhoPadrao = padrao.length();

    if (tamanhoPadrao == 0 || tamanhoTexto < tamanhoPadrao) return ocorrencias;

    // Varredura linear pelo texto
    for (int i = 0; i <= tamanhoTexto - tamanhoPadrao; i++) {
        bool coincide = true;
        for (int j = 0; j < tamanhoPadrao; j++) {
            // Ignoramos maiúsculas e minúsculas para facilitar a usabilidade
            char charTexto = tolower(texto[i + j]);
            char charPadrao = tolower(padrao[j]);
            
            if (!coincideCaractere(charTexto, charPadrao)) {
                coincide = false;
                break;
            }
        }
        if (coincide) {
            ocorrencias.push_back(i);
        }
    }
    
    return ocorrencias;
}

#endif