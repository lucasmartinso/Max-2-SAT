#include <cstdint>

#include "../src/formula.hpp"
#include "../src/sat.hpp"
#include "checa.hpp"

namespace {

// Referência independente do DPLL: testa as 2^n atribuições.
bool satisfativelForcaBruta(const Formula3SAT& f) {
    Atribuicao a(f.n + 1);
    for (std::uint32_t bits = 0; bits < (1u << f.n); bits++) {
        for (int v = 1; v <= f.n; v++) a[v] = (bits >> (v - 1)) & 1;
        if (avaliarFormula(f, a)) return true;
    }
    return false;
}

// Confere a resposta do oráculo contra a força bruta e, se for SAT, a
// atribuição devolvida contra o avaliador independente.
void conferir(const Formula3SAT& f) {
    std::optional<Atribuicao> r = resolverSAT(f);
    CHECA(r.has_value() == satisfativelForcaBruta(f));
    if (r) {
        CHECA(static_cast<int>(r->size()) == f.n + 1);
        CHECA(avaliarFormula(f, *r));
    }
}

void testeCasosConhecidos() {
    CHECA(resolverSAT(Formula3SAT{3, {}}).has_value());

    // As 8 cláusulas sobre x1,x2,x3 juntas são insatisfatíveis; tirando
    // qualquer uma delas a fórmula passa a ser satisfatível.
    Formula3SAT todas{3, {}};
    for (int s = 0; s < 8; s++) {
        todas.clausulas.push_back({s & 1 ? -1 : 1, s & 2 ? -2 : 2, s & 4 ? -3 : 3});
    }
    CHECA(!resolverSAT(todas).has_value());
    for (int i = 0; i < 8; i++) {
        Formula3SAT menos = todas;
        menos.clausulas.erase(menos.clausulas.begin() + i);
        conferir(menos);
    }

    // x4 e x5 não aparecem em nenhuma cláusula.
    conferir(Formula3SAT{5, {{1, -2, 3}, {-1, 2, -3}}});
    conferir(carregarInstancia("instancias/exemplo.cnf"));
}

void testeAleatoriasContraForcaBruta() {
    // Razões m/n de 2 a 8 cobrem os dois lados da transição SAT/UNSAT (~4,26).
    int sat = 0, unsat = 0;
    for (int n = 3; n <= 12; n++) {
        for (int razao = 2; razao <= 8; razao++) {
            for (std::uint32_t semente = 0; semente < 10; semente++) {
                Formula3SAT f = gerarFormulaAleatoria(n, razao * n, semente * 1000 + n);
                conferir(f);
                (resolverSAT(f) ? sat : unsat)++;
            }
        }
    }
    CHECA(sat > 100);
    CHECA(unsat > 100);
}

void testeInstanciaMaior() {
    for (std::uint32_t semente = 0; semente < 5; semente++) {
        Formula3SAT f = gerarFormulaAleatoria(60, 256, semente);
        std::optional<Atribuicao> r = resolverSAT(f);
        if (r) CHECA(avaliarFormula(f, *r));
    }
}

}  // namespace

int main() {
    testeCasosConhecidos();
    testeAleatoriasContraForcaBruta();
    testeInstanciaMaior();
    return relatarFalhas("teste_sat");
}
