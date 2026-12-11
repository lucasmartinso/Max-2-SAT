#include "reducao.hpp"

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
