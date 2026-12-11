#include <algorithm>
#include <cstdint>
#include <vector>

#include "../src/formula.hpp"
#include "../src/reducao.hpp"
#include "../src/sat.hpp"
#include "checa.hpp"

namespace {

// Contagem própria do teste, sem depender do código sob teste.
int contarSatisfeitas(const std::vector<std::vector<Literal>>& clausulas, const Atribuicao& a) {
    int total = 0;
    for (const auto& c : clausulas) {
        total += std::any_of(c.begin(), c.end(), [&](Literal l) { return valorLiteral(l, a); });
    }
    return total;
}

Atribuicao bitsParaAtribuicao(std::uint32_t bits, int n) {
    Atribuicao a(n + 1, false);
    for (int v = 1; v <= n; v++) a[v] = (bits >> (v - 1)) & 1;
    return a;
}

void testeFormatoDaInstancia() {
    Formula3SAT f = gerarFormulaAleatoria(7, 20, 3);
    InstanciaMax2SAT I = reduzir(f);
    CHECA(I.n2 == 7 + 20);
    CHECA(I.k == 7 * 20);
    CHECA(I.clausulas.size() == 10u * 20);
    for (const auto& c : I.clausulas) {
        CHECA(c.size() == 1 || c.size() == 2);
        for (Literal l : c) CHECA(l != 0 && variavel(l) <= I.n2);
    }

    InstanciaMax2SAT vazia = reduzir(Formula3SAT{4, {}});
    CHECA(vazia.n2 == 4 && vazia.k == 0 && vazia.clausulas.empty());
}

void testeGadgetDeUmaClausula() {
    InstanciaMax2SAT I = reduzir(Formula3SAT{5, {{1, -4, 5}, {-2, 3, -5}}});
    const std::vector<std::vector<Literal>> gadget2 = {
        {-2}, {3}, {-5}, {7},
        {2, -3}, {2, 5}, {-3, 5},
        {-2, -7}, {3, -7}, {-5, -7},
    };
    CHECA(std::equal(gadget2.begin(), gadget2.end(), I.clausulas.begin() + 10));
}

// A tabela da redução: para cada valor de (a, b, c), o melhor d satisfaz
// 7 cláusulas se a cláusula original é verdadeira e 6 se é falsa.
void testeTabelaDoGadget() {
    for (const Clausula3& c : {Clausula3{1, 2, 3}, Clausula3{-1, 2, -3}, Clausula3{-1, -2, -3}}) {
        Formula3SAT f{3, {c}};
        InstanciaMax2SAT I = reduzir(f);
        for (std::uint32_t bits = 0; bits < 8; bits++) {
            Atribuicao a = bitsParaAtribuicao(bits, 4);
            a[4] = false;
            int comDFalso = contarSatisfeitas(I.clausulas, a);
            a[4] = true;
            int comDVerdadeiro = contarSatisfeitas(I.clausulas, a);
            int melhor = std::max(comDFalso, comDVerdadeiro);

            CHECA(comDFalso <= 7 && comDVerdadeiro <= 7);
            Atribuicao soX(a.begin(), a.begin() + 4);
            CHECA(melhor == (avaliarFormula(f, soX) ? 7 : 6));
        }
    }
}

// Equivalência da redução em fórmulas pequenas, sem solver de Max-2-SAT:
// o máximo de cláusulas satisfeitas (por força bruta em todas as 2^n2
// atribuições) atinge k se e somente se o DPLL diz que a fórmula é SAT.
void testeEquivalenciaPorForcaBruta() {
    int sat = 0, unsat = 0;
    for (int n = 3; n <= 4; n++) {
        for (int m = 1; m <= 16 - n; m++) {
            for (std::uint32_t semente = 0; semente < 6; semente++) {
                Formula3SAT f = gerarFormulaAleatoria(n, m, semente * 100 + n * 17 + m);
                InstanciaMax2SAT I = reduzir(f);
                int maximo = 0;
                for (std::uint32_t bits = 0; bits < (1u << I.n2); bits++) {
                    maximo = std::max(maximo, contarSatisfeitas(I.clausulas, bitsParaAtribuicao(bits, I.n2)));
                }
                bool formulaSat = resolverSAT(f).has_value();
                CHECA(maximo <= I.k);
                CHECA((maximo == I.k) == formulaSat);
                (formulaSat ? sat : unsat)++;
            }
        }
    }
    CHECA(sat > 0);
    CHECA(unsat > 0);
}

}  // namespace

int main() {
    testeFormatoDaInstancia();
    testeGadgetDeUmaClausula();
    testeTabelaDoGadget();
    testeEquivalenciaPorForcaBruta();
    return relatarFalhas("teste_reducao");
}
