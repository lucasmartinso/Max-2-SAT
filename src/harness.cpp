#include "harness.hpp"

#include "formula.hpp"
#include "max2sat.hpp"
#include "reducao.hpp"
#include "sat.hpp"

bool executarProtocolo(const Formula3SAT& formula, std::ostream& log, bool& satisfativel) {
    bool ok = true;
    auto falha = [&](const char* mensagem) {
        log << "  FALHA: " << mensagem << '\n';
        ok = false;
    };

    const std::optional<Atribuicao> atribuicao = resolverSAT(formula);
    satisfativel = atribuicao.has_value();
    if (satisfativel && !avaliarFormula(formula, *atribuicao)) falha("o oraculo SAT devolveu atribuicao invalida");

    const InstanciaMax2SAT instancia = reduzir(formula);
    const std::optional<Atribuicao> solucao = resolverMax2SAT(instancia);

    if (solucao.has_value() != satisfativel) falha("equivalencia violada (alvo e SAT discordam)");

    if (satisfativel) {
        if (!verificar(instancia, ida(formula, instancia, *atribuicao))) falha("ida nao produziu solucao valida");
    }

    if (solucao) {
        if (!verificar(instancia, *solucao)) falha("o solver do alvo devolveu solucao invalida");
        if (!avaliarFormula(formula, volta(formula, instancia, *solucao))) falha("volta nao produziu atribuicao que satisfaz a formula");
    }
    return ok;
}
