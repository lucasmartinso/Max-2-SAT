#include <cstdlib>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "formula.hpp"
#include "harness.hpp"
#include "reducao.hpp"
#include "sat.hpp"

namespace {

void uso() {
    std::cerr << "uso:\n"
                 "  max2sat gerar <n> <m> <semente> <saida.cnf>\n"
                 "  max2sat mostrar <formula.cnf>\n"
                 "  max2sat sat <formula.cnf>\n"
                 "  max2sat reduzir <formula.cnf>\n"
                 "  max2sat harness <n> <m> <quantidade> <semente>\n";
}

// Roda o protocolo da Seção 4.2 em `quantidade` fórmulas aleatórias
// (sementes semente, semente + 1, ...). Devolve true se todas passam.
bool harness(int n, int m, int quantidade, std::uint32_t semente) {
    bool tudoOk = true;
    for (int i = 0; i < quantidade; i++) {
        Formula3SAT f = gerarFormulaAleatoria(n, m, semente + i);
        bool satisfativel = false;
        std::ostringstream log;
        bool ok = executarProtocolo(f, log, satisfativel);
        std::cout << "formula " << i << " (semente " << semente + i << "): "
                  << (satisfativel ? "SAT  " : "UNSAT") << (ok ? " ok\n" : " FALHOU\n") << log.str();
        tudoOk &= ok;
    }
    return tudoOk;
}

void mostrar(const Formula3SAT& formula) {
    std::cout << "n = " << formula.n << ", m = " << formula.clausulas.size() << '\n';
    for (const Clausula3& c : formula.clausulas) {
        std::cout << "  (";
        for (int j = 0; j < 3; j++) {
            if (j > 0) std::cout << " v ";
            std::cout << (c[j] < 0 ? "~x" : "x") << variavel(c[j]);
        }
        std::cout << ")\n";
    }
}

// Saída no estilo dos SAT solvers: "SAT" seguido dos literais verdadeiros
// da atribuição, ou "UNSAT".
void sat(const Formula3SAT& formula) {
    std::optional<Atribuicao> r = resolverSAT(formula);
    if (!r) {
        std::cout << "UNSAT\n";
        return;
    }
    std::cout << "SAT\n";
    for (int v = 1; v <= formula.n; v++) std::cout << ((*r)[v] ? v : -v) << (v < formula.n ? ' ' : '\n');
}

// Imprime no formato do Anexo A: (n2, clausulas, k).
void imprimirInstancia(const InstanciaMax2SAT& I) {
    std::cout << '(' << I.n2 << ", [";
    for (std::size_t i = 0; i < I.clausulas.size(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << '[';
        for (std::size_t j = 0; j < I.clausulas[i].size(); j++) {
            std::cout << (j > 0 ? ", " : "") << I.clausulas[i][j];
        }
        std::cout << ']';
    }
    std::cout << "], " << I.k << ")\n";
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        uso();
        return EXIT_FAILURE;
    }
    const std::string comando = argv[1];
    try {
        if (comando == "gerar" && argc == 6) {
            Formula3SAT f = gerarFormulaAleatoria(std::stoi(argv[2]), std::stoi(argv[3]),
                                                  static_cast<std::uint32_t>(std::stoul(argv[4])));
            salvarFormula(f, argv[5]);
            std::cout << "formula salva em " << argv[5] << '\n';
        } else if (comando == "mostrar" && argc == 3) {
            mostrar(carregarInstancia(argv[2]));
        } else if (comando == "sat" && argc == 3) {
            sat(carregarInstancia(argv[2]));
        } else if (comando == "reduzir" && argc == 3) {
            imprimirInstancia(reduzir(carregarInstancia(argv[2])));
        } else if (comando == "harness" && argc == 6) {
            return harness(std::stoi(argv[2]), std::stoi(argv[3]), std::stoi(argv[4]),
                           static_cast<std::uint32_t>(std::stoul(argv[5])))
                       ? EXIT_SUCCESS
                       : EXIT_FAILURE;
        } else {
            uso();
            return EXIT_FAILURE;
        }
    } catch (const std::exception& e) {
        std::cerr << "erro: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
