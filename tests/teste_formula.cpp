#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "../src/formula.hpp"

namespace {

int falhas = 0;

#define CHECA(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::cerr << __FILE__ << ':' << __LINE__ << ": falhou " #cond "\n"; \
            falhas++;                                                        \
        }                                                                    \
    } while (0)

std::string escreverTemporario(const std::string& conteudo) {
    static int contador = 0;
    std::string caminho = "build/teste_tmp_" + std::to_string(contador++) + ".cnf";
    std::ofstream(caminho) << conteudo;
    return caminho;
}

bool rejeita(const std::string& conteudo) {
    std::string caminho = escreverTemporario(conteudo);
    try {
        carregarInstancia(caminho);
    } catch (const std::runtime_error&) {
        std::remove(caminho.c_str());
        return true;
    }
    std::remove(caminho.c_str());
    return false;
}

void testeCarregarExemplo() {
    Formula3SAT f = carregarInstancia("instancias/exemplo.cnf");
    CHECA(f.n == 4);
    CHECA(f.clausulas.size() == 3);
    CHECA((f.clausulas[0] == Clausula3{1, 2, -3}));
    CHECA((f.clausulas[1] == Clausula3{-1, 3, 4}));
    CHECA((f.clausulas[2] == Clausula3{-2, -3, -4}));  // cláusula quebrada em duas linhas
}

void testeRejeitaEntradasInvalidas() {
    CHECA(rejeita("1 2 3 0\n"));                      // sem cabeçalho
    CHECA(rejeita("p cnf 3 1\n1 2 0\n"));             // dois literais
    CHECA(rejeita("p cnf 4 1\n1 2 3 4 0\n"));         // quatro literais
    CHECA(rejeita("p cnf 3 1\n1 -1 2 0\n"));          // variável repetida
    CHECA(rejeita("p cnf 3 1\n1 2 4 0\n"));           // variável fora de 1..n
    CHECA(rejeita("p cnf 3 2\n1 2 3 0\n"));           // m errado
    CHECA(rejeita("p cnf 3 1\n1 2 3\n"));             // sem 0 final
    CHECA(rejeita("p cnf 3 1\n1 2 x 0\n"));           // token inválido
    CHECA(!rejeita("c comentario\np cnf 3 1\n1 2 3 0\n%\n0\n"));
}

}  // namespace

int main() {
    testeCarregarExemplo();
    testeRejeitaEntradasInvalidas();
    if (falhas > 0) {
        std::cerr << falhas << " verificacao(oes) falharam\n";
        return 1;
    }
    std::cout << "teste_formula: todos os testes passaram\n";
    return 0;
}
