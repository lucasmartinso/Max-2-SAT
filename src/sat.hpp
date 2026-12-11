#pragma once

#include <optional>

#include "tipos.hpp"

// Oráculo SAT (passo 1 do protocolo): DPLL com propagação de cláusulas
// unitárias. Devolve uma atribuição que satisfaz a fórmula ou nullopt se ela
// for insatisfatível. Variáveis que não influenciam o resultado ficam falsas.
std::optional<Atribuicao> resolverSAT(const Formula3SAT& formula);
