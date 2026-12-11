#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#include "formula.hpp"

namespace {

void uso() {
    std::cerr << "uso:\n"
                 "  max2sat mostrar <formula.cnf>\n";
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

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        uso();
        return EXIT_FAILURE;
    }
    const std::string comando = argv[1];
    try {
        if (comando == "mostrar" && argc == 3) {
            mostrar(carregarInstancia(argv[2]));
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
