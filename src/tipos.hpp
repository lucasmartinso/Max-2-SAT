#pragma once

#include <array>
#include <vector>

// Literal no estilo DIMACS: +i representa x_i e -i representa ¬x_i (i >= 1).
using Literal = int;

using Clausula3 = std::array<Literal, 3>;

struct Formula3SAT {
    int n = 0;                         // variáveis x_1..x_n
    std::vector<Clausula3> clausulas;  // m = clausulas.size()
};

// Instância do problema-alvo (Anexo A): (n2, clausulas, k).
// Cada cláusula tem um ou dois literais sobre as variáveis 1..n2.
struct InstanciaMax2SAT {
    int n2 = 0;
    std::vector<std::vector<Literal>> clausulas;
    int k = 0;
};

// Atribuição indexada por variável: atrib[i] é o valor de x_i.
// A posição 0 não é usada, então o tamanho é n + 1.
using Atribuicao = std::vector<bool>;

inline int variavel(Literal l) { return l > 0 ? l : -l; }

inline bool valorLiteral(Literal l, const Atribuicao& atrib) {
    return l > 0 ? atrib[l] : !atrib[-l];
}
