#pragma once

#include <optional>

#include "tipos.hpp"

// Solver exato do problema-alvo (passo 3 do protocolo): busca com poda que
// devolve uma atribuição satisfazendo pelo menos k cláusulas, ou nullopt se
// não existe. Não conhece a estrutura da redução.
//
// As variáveis são decididas na ordem em que aparecem nas cláusulas. A poda
// descarta o ramo quando as cláusulas já falsificadas, somadas ao mínimo
// possível entre as cláusulas ainda totalmente livres, excedem o orçamento
// (total - k). O mínimo das cláusulas livres é calculado por força bruta em
// blocos pequenos, o que é um limite inferior válido.
std::optional<Atribuicao> resolverMax2SAT(const InstanciaMax2SAT& instancia);
