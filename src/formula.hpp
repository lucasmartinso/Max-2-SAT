#pragma once

#include <cstdint>
#include <string>

#include "tipos.hpp"

// Lê uma fórmula 3-CNF em formato DIMACS. Lança std::runtime_error se o
// arquivo não respeitar a convenção do enunciado: exatamente três literais
// por cláusula, sobre variáveis distintas, todas em 1..n.
Formula3SAT carregarInstancia(const std::string& arquivo);

void salvarFormula(const Formula3SAT& formula, const std::string& arquivo);

Formula3SAT gerarFormulaAleatoria(int n, int m, std::uint32_t semente);

// Avaliador independente: não depende da redução nem dos solvers, só da
// fórmula original e da atribuição.
bool avaliarFormula(const Formula3SAT& formula, const Atribuicao& atrib);
