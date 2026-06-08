#ifndef DICIONARIO_HPP
#define DICIONARIO_HPP

#include <string>
#include <vector>
#include <fstream>
#include <iostream>

class DicionarioHash {
private:
    static const int TAMANHO_TABELA = 100003; 
    std::vector<std::vector<std::string>> tabela;

    int calcularHash(const std::string& palavra) const {
        unsigned long hash = 5381;
        for (char c : palavra) {
            hash = ((hash << 5) + hash) + c; 
        }
        return hash % TAMANHO_TABELA;
    }

public:
    DicionarioHash() {
        tabela.resize(TAMANHO_TABELA);
    }

    void inserirPalavra(const std::string& palavra) {
        int indice = calcularHash(palavra);
        tabela[indice].push_back(palavra);
    }

    bool palavraExiste(const std::string& palavra) const {
        int indice = calcularHash(palavra);
        for (const std::string& p : tabela[indice]) {
            if (p == palavra) {
                return true; 
            }
        }
        return false; 
    }

    bool carregarDeArquivo(const std::string& caminhoArquivo) {
        std::ifstream arquivo(caminhoArquivo);
        
        if (!arquivo.is_open()) {
            std::cerr << "Erro: Nao foi possivel abrir o dicionario: " << caminhoArquivo << std::endl;
            return false;
        }

        std::string palavra;
        int contador = 0;
        
        while (std::getline(arquivo, palavra)) {
            if (!palavra.empty()) {
                if (palavra.back() == '\r') palavra.pop_back(); 
                inserirPalavra(palavra);
                contador++;
            }
        }
        
        arquivo.close();
        return true;
    }

    // NOVO MÉTODO QUE O MAIN ESTAVA PROCURANDO!
    // Ele extrai todas as palavras válidas da tabela para o Levenshtein poder testar.
    std::vector<std::string> obterTodasPalavras() const {
        std::vector<std::string> todas;
        for (const auto& gaveta : tabela) {
            for (const auto& palavra : gaveta) {
                todas.push_back(palavra);
            }
        }
        return todas;
    }
};

#endif