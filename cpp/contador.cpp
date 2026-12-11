#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

struct Resultado { long linhas = 0, palavras = 0, chars = 0; };

Resultado processar(const std::string& nome) {
    std::ifstream in(nome);                 // aquisição = inicialização
    if (!in) throw std::runtime_error("nao foi possivel abrir: " + nome);

    Resultado r;
    std::string linha;
    while (std::getline(in, linha)) {
        if (linha.find("#ERRO#") != std::string::npos)
            throw std::runtime_error("#ERRO# encontrado em " + nome);  // destrutor fecha 'in'
        r.linhas++;
        r.chars += linha.size();
        std::istringstream ss(linha);
        std::string p;
        while (ss >> p) r.palavras++;
    }
    if (in.bad()) throw std::runtime_error("erro de leitura: " + nome);
    return r;                               // destrutor fecha 'in'
}

int main(int argc, char* argv[]) {
    Resultado total;
    for (int i = 1; i < argc; ++i) {
        try {
            Resultado r = processar(argv[i]);
            std::cout << argv[i] << ": " << r.linhas << " linhas, "
                      << r.palavras << " palavras, " << r.chars << " caracteres\n";
            total.linhas += r.linhas; total.palavras += r.palavras; total.chars += r.chars;
        } catch (const std::exception& e) {
            std::cerr << "ERRO: " << e.what() << "\n";
        }
    }
    std::cout << "TOTAL: " << total.linhas << " linhas, " << total.palavras
              << " palavras, " << total.chars << " caracteres\n";
}