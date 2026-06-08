#ifndef LEITOR_HPP
#define LEITOR_HPP

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

inline std::string lerArquivoCompleto(const std::string& caminhoArquivo) {
    std::ifstream arquivo(caminhoArquivo);
    
    if (!arquivo.is_open()) {
        std::cerr << "Erro: Nao foi possivel abrir o arquivo: " << caminhoArquivo << std::endl;
        return ""; 
    }

    std::ostringstream buffer;
    buffer << arquivo.rdbuf(); 
    
    return buffer.str(); 
}

#endif