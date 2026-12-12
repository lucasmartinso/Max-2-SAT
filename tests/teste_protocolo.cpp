#include <algorithm>
#include <cstdint>
#include <iostream>
#include <sstream>

#include "../src/formula.hpp"
#include "../src/harness.hpp"
#include "../src/max2sat.hpp"
#include "../src/reducao.hpp"
#include "../src/sat.hpp"
#include "checa.hpp"

namespace {

// Máximo de cláusulas satisfeitas por força bruta, independente do solver.
int maximoPorForcaBruta(const InstanciaMax2SAT& I) {
    int maximo = 0;
    for (std::uint32_t bits = 0; bits < (1u << I.n2); bits++) {
        Atribuicao a(I.n2 + 1, false);
        for (int v = 1; v <= I.n2; v++) a[v] = (bits >> (v - 1)) & 1;
        maximo = std::max(maximo, contarSatisfeitas(I, a));
    }
    return maximo;
}

void testeVerificar() {
    InstanciaMax2SAT I{2, {{1}, {-1}, {2}}, 2};
    CHECA(verificar(I, Atribuicao{false, true, true}));     // satisfaz {1} e {2}
    CHECA(!verificar(I, Atribuicao{false, false, false}));  // satisfaz só {-1}
    CHECA(!verificar(I, Atribuicao{false, true}));          // tamanho errado
    CHECA(!verificar(InstanciaMax2SAT{2, {{1, 2, -1}}, 0}, Atribuicao{false, true, true}));  // cláusula com 3 literais
    CHECA(!verificar(InstanciaMax2SAT{2, {{3}}, 0}, Atribuicao{false, true, true}));         // variável fora de 1..n2
}

void testeSolverContraForcaBruta() {
    for (int n = 3; n <= 4; n++) {
        for (int m = 1; m <= 12 - n; m++) {
            for (std::uint32_t semente = 0; semente < 4; semente++) {
                InstanciaMax2SAT I = reduzir(gerarFormulaAleatoria(n, m, semente * 31 + m));
                const int maximo = maximoPorForcaBruta(I);
                for (int k : {maximo - 1, maximo, maximo + 1}) {
                    I.k = k;
                    std::optional<Atribuicao> r = resolverMax2SAT(I);
                    CHECA(r.has_value() == (k <= maximo));
                    if (r) CHECA(verificar(I, *r));
                }
            }
        }
    }
}

// Protocolo completo em fórmulas aleatórias dos dois lados da transição
// SAT/UNSAT (razão m/n ~ 4,26).
void testeProtocolo() {
    int sat = 0, unsat = 0;
    for (int n : {4, 6, 8, 10, 12}) {
        for (int razao : {2, 4, 6, 8}) {
            for (std::uint32_t semente = 0; semente < 3; semente++) {
                Formula3SAT f = gerarFormulaAleatoria(n, razao * n, semente * 7 + n);
                std::ostringstream log;
                bool satisfativel = false;
                bool ok = executarProtocolo(f, log, satisfativel);
                if (!ok) std::cerr << "n=" << n << " m=" << razao * n << " semente=" << semente * 7 + n << '\n' << log.str();
                CHECA(ok);
                (satisfativel ? sat : unsat)++;
            }
        }
    }
    CHECA(sat >= 10);
    CHECA(unsat >= 10);
}

void testeVoltaEIda() {
    Formula3SAT f{3, {{1, 2, 3}, {-1, -2, -3}}};
    InstanciaMax2SAT I = reduzir(f);
    Atribuicao x{false, true, false, false};
    Atribuicao s = ida(f, I, x);
    CHECA(s.size() == static_cast<std::size_t>(I.n2) + 1);
    CHECA(verificar(I, s));
    CHECA(volta(f, I, s) == x);

    // Atribuição que não satisfaz: nenhum d_i fecha o gadget com 7 cláusulas.
    CHECA(!verificar(I, ida(f, I, Atribuicao{false, true, true, true})));
}

}  // namespace

int main() {
    testeVerificar();
    testeSolverContraForcaBruta();
    testeProtocolo();
    testeVoltaEIda();
    return relatarFalhas("teste_protocolo");
}
