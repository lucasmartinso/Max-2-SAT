#pragma once

#include "tipos.hpp"

// Redução 3-SAT -> Max-2-SAT (Garey, Johnson e Stockmeyer, 1976).
//
// Cada cláusula C_i = (a v b v c) ganha uma variável nova d_i e vira um
// gadget de 10 cláusulas:
//
//   (a) (b) (c) (d_i)
//   (~a v ~b) (~a v ~c) (~b v ~c)
//   (a v ~d_i) (b v ~d_i) (c v ~d_i)
//
// Escolhendo bem d_i, o gadget satisfaz 7 cláusulas quando C_i é verdadeira
// e no máximo 6 quando é falsa; nunca mais que 7. Com k = 7m, a instância é
// "sim" se e somente se a fórmula é satisfatível.
//
// Layout da instância: x_1..x_n mantêm seus índices, d_i é a variável n + i
// (i = 1..m) e o gadget de C_i ocupa as cláusulas [10(i-1), 10i).
constexpr int CLAUSULAS_POR_GADGET = 10;
constexpr int SATISFEITAS_POR_GADGET = 7;

inline int variavelDoGadget(const Formula3SAT& formula, int i) { return formula.n + i; }

InstanciaMax2SAT reduzir(const Formula3SAT& formula);

// Número de cláusulas da instância satisfeitas pela atribuição (tamanho n2 + 1).
int contarSatisfeitas(const InstanciaMax2SAT& instancia, const Atribuicao& atrib);

// Verificador polinomial: a solução é uma atribuição de tamanho n2 + 1 que
// satisfaz pelo menos k cláusulas.
bool verificar(const InstanciaMax2SAT& instancia, const Atribuicao& solucao);

// Ida: estende uma atribuição que satisfaz a fórmula escolhendo, para cada
// gadget, o valor de d_i que satisfaz mais cláusulas. Se C_i é verdadeira o
// gadget chega a 7, então o total atinge k = 7m.
Atribuicao ida(const Formula3SAT& formula, const InstanciaMax2SAT& instancia, const Atribuicao& atrib);

// Volta: descarta as variáveis d_i. Uma solução válida satisfaz >= 7m cláusulas
// e cada gadget satisfaz no máximo 7, logo todos satisfazem exatamente 7, o que
// só é possível se C_i é verdadeira sob x_1..x_n.
Atribuicao volta(const Formula3SAT& formula, const InstanciaMax2SAT& instancia, const Atribuicao& solucao);
