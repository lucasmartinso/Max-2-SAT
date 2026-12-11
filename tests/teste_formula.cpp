#include <cstdio>
#include <fstream>
#include <iostream>
#include <set>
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

Atribuicao atribuicao(std::initializer_list<bool> valores) {
    Atribuicao a{false};
    a.insert(a.end(), valores);
    return a;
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

void testeSalvarECarregar() {
    Formula3SAT original = gerarFormulaAleatoria(10, 40, 7);
    std::string caminho = escreverTemporario("");
    salvarFormula(original, caminho);
    Formula3SAT lida = carregarInstancia(caminho);
    std::remove(caminho.c_str());
    CHECA(lida.n == original.n);
    CHECA(lida.clausulas == original.clausulas);
}

void testeGerador() {
    for (std::uint32_t semente = 0; semente < 50; semente++) {
        Formula3SAT f = gerarFormulaAleatoria(5, 30, semente);
        CHECA(f.n == 5);
        CHECA(f.clausulas.size() == 30);
        for (const Clausula3& c : f.clausulas) {
            std::set<int> vars{variavel(c[0]), variavel(c[1]), variavel(c[2])};
            CHECA(vars.size() == 3);
            CHECA(*vars.begin() >= 1 && *vars.rbegin() <= 5);
        }
    }
    CHECA(gerarFormulaAleatoria(8, 20, 42).clausulas == gerarFormulaAleatoria(8, 20, 42).clausulas);
    CHECA(gerarFormulaAleatoria(8, 20, 42).clausulas != gerarFormulaAleatoria(8, 20, 43).clausulas);
    CHECA(gerarFormulaAleatoria(3, 0, 1).clausulas.empty());
}

void testeAvaliador() {
    // (x1 v x2 v x3) ^ (~x1 v ~x2 v ~x3): satisfeita sse nem tudo é igual.
    Formula3SAT f{3, {{1, 2, 3}, {-1, -2, -3}}};
    CHECA(!avaliarFormula(f, atribuicao({false, false, false})));
    CHECA(!avaliarFormula(f, atribuicao({true, true, true})));
    CHECA(avaliarFormula(f, atribuicao({true, false, false})));
    CHECA(avaliarFormula(f, atribuicao({false, true, true})));

    // As 8 cláusulas sobre x1,x2,x3 juntas são insatisfatíveis.
    Formula3SAT todas{3, {}};
    for (int s = 0; s < 8; s++) {
        todas.clausulas.push_back({s & 1 ? -1 : 1, s & 2 ? -2 : 2, s & 4 ? -3 : 3});
    }
    for (int s = 0; s < 8; s++) {
        CHECA(!avaliarFormula(todas, atribuicao({bool(s & 1), bool(s & 2), bool(s & 4)})));
    }

    CHECA(avaliarFormula(Formula3SAT{3, {}}, atribuicao({false, false, false})));

    bool lancou = false;
    try {
        avaliarFormula(f, atribuicao({true}));
    } catch (const std::invalid_argument&) {
        lancou = true;
    }
    CHECA(lancou);
}

}  // namespace

int main() {
    testeCarregarExemplo();
    testeRejeitaEntradasInvalidas();
    testeSalvarECarregar();
    testeGerador();
    testeAvaliador();
    if (falhas > 0) {
        std::cerr << falhas << " verificacao(oes) falharam\n";
        return 1;
    }
    std::cout << "teste_formula: todos os testes passaram\n";
    return 0;
}
