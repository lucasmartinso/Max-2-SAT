#include "reducao.hpp"

#include <algorithm>
#include <stdexcept>

namespace {

bool clausulaSatisfeita(const std::vector<Literal>& clausula, const Atribuicao& atrib) {
    return std::any_of(clausula.begin(), clausula.end(), [&](Literal l) { return valorLiteral(l, atrib); });
}

int satisfeitasNoGadget(const InstanciaMax2SAT& instancia, int i, const Atribuicao& atrib) {
    int total = 0;
    for (int j = CLAUSULAS_POR_GADGET * (i - 1); j < CLAUSULAS_POR_GADGET * i; j++) {
        total += clausulaSatisfeita(instancia.clausulas[j], atrib);
    }
    return total;
}

}  // namespace

InstanciaMax2SAT reduzir(const Formula3SAT& formula) {
    const int m = static_cast<int>(formula.clausulas.size());

    InstanciaMax2SAT instancia;
    instancia.n2 = formula.n + m;
    instancia.k = SATISFEITAS_POR_GADGET * m;
    instancia.clausulas.reserve(CLAUSULAS_POR_GADGET * m);

    for (int i = 1; i <= m; i++) {
        const auto [a, b, c] = formula.clausulas[i - 1];
        const Literal d = variavelDoGadget(formula, i);
        instancia.clausulas.insert(instancia.clausulas.end(), {
            {a}, {b}, {c}, {d},
            {-a, -b}, {-a, -c}, {-b, -c},
            {a, -d}, {b, -d}, {c, -d},
        });
    }
    return instancia;
}

int contarSatisfeitas(const InstanciaMax2SAT& instancia, const Atribuicao& atrib) {
    return static_cast<int>(std::count_if(instancia.clausulas.begin(), instancia.clausulas.end(),
                                          [&](const std::vector<Literal>& c) { return clausulaSatisfeita(c, atrib); }));
}

bool verificar(const InstanciaMax2SAT& instancia, const Atribuicao& solucao) {
    if (solucao.size() != static_cast<std::size_t>(instancia.n2) + 1) return false;
    for (const auto& c : instancia.clausulas) {
        if (c.empty() || c.size() > 2) return false;
        for (Literal l : c) {
            if (l == 0 || variavel(l) > instancia.n2) return false;
        }
    }
    return contarSatisfeitas(instancia, solucao) >= instancia.k;
}

Atribuicao ida(const Formula3SAT& formula, const InstanciaMax2SAT& instancia, const Atribuicao& atrib) {
    if (atrib.size() != static_cast<std::size_t>(formula.n) + 1) {
        throw std::invalid_argument("atribuicao com tamanho diferente de n + 1");
    }
    Atribuicao solucao(instancia.n2 + 1, false);
    std::copy(atrib.begin(), atrib.end(), solucao.begin());
    const int m = static_cast<int>(formula.clausulas.size());
    for (int i = 1; i <= m; i++) {
        const int d = variavelDoGadget(formula, i);
        solucao[d] = false;
        const int comFalso = satisfeitasNoGadget(instancia, i, solucao);
        solucao[d] = true;
        const int comVerdadeiro = satisfeitasNoGadget(instancia, i, solucao);
        solucao[d] = comVerdadeiro > comFalso;
    }
    return solucao;
}

Atribuicao volta(const Formula3SAT& formula, const InstanciaMax2SAT& instancia, const Atribuicao& solucao) {
    if (solucao.size() != static_cast<std::size_t>(instancia.n2) + 1) {
        throw std::invalid_argument("solucao com tamanho diferente de n2 + 1");
    }
    return Atribuicao(solucao.begin(), solucao.begin() + formula.n + 1);
}
