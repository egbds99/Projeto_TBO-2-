#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>
#include <limits>
#include "Leitor.hpp"
#include "Algoritmos.hpp"
#include "Dicionario.hpp"
#include "KMP.hpp"
#include "Curinga.hpp"

using namespace std;

string limparPalavra(const string& palavra) {
    string limpa = "";
    for (char c : palavra) {
        if (isalpha(c)) {
            limpa += tolower(c);
        }
    }
    return limpa;
}

void exibirMenu() {
    cout << "\n=========================================" << endl;
    cout << "   TEXT MINER - PROJETO FINAL" << endl;
    cout << "=========================================" << endl;
    cout << "   [ FERRAMENTAS DE ANALISE ]" << endl;
    cout << "1. Busca KMP Exata (Tarefa 1)" << endl;
    cout << "2. Busca com Curinga '*' (Tarefa 2)" << endl;
    cout << "3. Corretor e Sugestoes (Tarefas 5 e 6)" << endl;
    cout << "\n   [ GERENCIAMENTO DE TEXTO ]" << endl;
    cout << "4. Carregar texto de arquivo (.txt)" << endl;
    cout << "5. Inserir texto manualmente" << endl;
    cout << "6. Visualizar texto atual" << endl;
    cout << "0. Sair" << endl;
    cout << "=========================================" << endl;
    cout << "Escolha uma opcao: ";
}

int main() {
    int opcao;
    DicionarioHash dicionario;
    string textoAtual = ""; // O "Estado" do nosso sistema
    
    if (!dicionario.carregarDeArquivo("dicionario.txt")) {
        cout << "Aviso: dicionario.txt nao encontrado." << endl;
    }

    do {
        exibirMenu();
        cin >> opcao;

        if (opcao == 1) {
            if (textoAtual.empty()) {
                cout << "-> Erro: O texto atual esta vazio. Carregue ou insira um texto primeiro (Opcoes 4 ou 5)." << endl;
                continue;
            }
            
            cout << "\n[Busca KMP Exata]" << endl;
            string textoMinusculo = "";
            for(char c : textoAtual) textoMinusculo += tolower(c);

            string padrao;
            cout << "Digite a palavra que deseja buscar no texto: ";
            cin >> padrao;
            
            string padraoMinusculo = limparPalavra(padrao);
            vector<int> resultados = buscarKMP(textoMinusculo, padraoMinusculo);

            if (resultados.empty()) {
                cout << "-> A palavra '" << padrao << "' nao foi encontrada." << endl;
            } else {
                cout << "-> Encontrada " << resultados.size() << " vez(es) nas posicoes (bytes):" << endl;
                for (int pos : resultados) cout << "   - Posicao: " << pos << endl;
            }

        } else if (opcao == 2) {
            if (textoAtual.empty()) {
                cout << "-> Erro: O texto atual esta vazio. Carregue ou insira um texto primeiro." << endl;
                continue;
            }
            
            cout << "\n[Busca com Curinga]" << endl;
            string padrao;
            cout << "Digite o padrao com curinga (ex: sist*ma): ";
            cin >> padrao;
            
            vector<int> resultados = buscarComCuringa(textoAtual, padrao);

            if (resultados.empty()) {
                cout << "-> Nenhum padrao '" << padrao << "' foi encontrado." << endl;
            } else {
                cout << "-> Encontrado " << resultados.size() << " vez(es) nas posicoes:" << endl;
                for (int pos : resultados) cout << "   - Posicao: " << pos << endl;
            }

        } else if (opcao == 3) {
            if (textoAtual.empty()) {
                cout << "-> Erro: O texto atual esta vazio. Carregue ou insira um texto primeiro." << endl;
                continue;
            }

            cout << "\n[Iniciando Analise do Texto...]\n" << endl;
            stringstream fluxoTexto(textoAtual);
            string palavraBruta;
            int errosEncontrados = 0;
            vector<string> palavrasValidas = dicionario.obterTodasPalavras();

            while (fluxoTexto >> palavraBruta) {
                string palavraLimpa = limparPalavra(palavraBruta);
                if (palavraLimpa.length() <= 2) continue;

                if (!dicionario.palavraExiste(palavraLimpa)) {
                    errosEncontrados++;
                    cout << "-> Erro encontrado: '" << palavraBruta << "'" << endl;
                    
                    string melhorSugestao = "";
                    int menorCusto = numeric_limits<int>::max();

                    for (const string& palavraCorreta : palavrasValidas) {
                        int custoAtual = calcularDistanciaLevenshtein(palavraLimpa, palavraCorreta);
                        if (custoAtual < menorCusto) {
                            menorCusto = custoAtual;
                            melhorSugestao = palavraCorreta;
                        }
                    }
                    
                    if (menorCusto <= 3 && !melhorSugestao.empty()) {
                        cout << "   Sugestao: Voce quis dizer '" << melhorSugestao << "'? (Custo: " << menorCusto << ")\n";
                    } else {
                        cout << "   Sugestao: Nenhuma palavra parecida encontrada no dicionario.\n";
                    }
                }
            }
            cout << "\nAnalise concluida! Total de erros: " << errosEncontrados << endl;

        } else if (opcao == 4) {
            cout << "\n[Carregar de Arquivo]" << endl;
            string nomeArquivo;
            cout << "Digite o nome do arquivo (ex: texto_exemplo.txt): ";
            cin >> nomeArquivo;
            
            string textoCarregado = lerArquivoCompleto(nomeArquivo);
            if (!textoCarregado.empty()) {
                textoAtual = textoCarregado;
                cout << "-> Sucesso! Arquivo carregado na memoria." << endl;
            }

        } else if (opcao == 5) {
            cout << "\n[Inserir Texto Manualmente]" << endl;
            cout << "Digite o texto abaixo (pressione Enter para finalizar):" << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpa o buffer do cin
            getline(cin, textoAtual);
            cout << "-> Sucesso! Texto salvo na memoria." << endl;

        } else if (opcao == 6) {
            cout << "\n[Texto Atual]" << endl;
            if (textoAtual.empty()) {
                cout << "-> O texto atual esta vazio." << endl;
            } else {
                cout << "-----------------------------------------" << endl;
                cout << textoAtual << endl;
                cout << "-----------------------------------------" << endl;
            }

        } else if (opcao != 0) {
            cout << "Opcao invalida!" << endl;
        }

    } while (opcao != 0);

    return 0;
}