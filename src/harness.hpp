#pragma once

#include <ostream>

#include "tipos.hpp"

// Protocolo de validação experimental (Seção 4.2 do enunciado) para uma
// fórmula: classifica com o oráculo SAT, reduz, resolve a instância com o
// solver exato do alvo, confere a equivalência e testa ida e volta com o
// avaliador independente da fórmula. Devolve true se todas as etapas passam;
// cada falha é descrita em `log`. `satisfativel` recebe a classificação do
// passo 1.
bool executarProtocolo(const Formula3SAT& formula, std::ostream& log, bool& satisfativel);
