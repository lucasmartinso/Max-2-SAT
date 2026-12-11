#pragma once

#include <string>

#include "tipos.hpp"

// Lê uma fórmula 3-CNF em formato DIMACS. Lança std::runtime_error se o
// arquivo não respeitar a convenção do enunciado: exatamente três literais
// por cláusula, sobre variáveis distintas, todas em 1..n.
Formula3SAT carregarInstancia(const std::string& arquivo);
