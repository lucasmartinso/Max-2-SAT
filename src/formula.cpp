#include "formula.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

void validarClausula(const Clausula3& c, int n, std::size_t indice) {
    for (int i = 0; i < 3; i++) {
        if (c[i] == 0 || variavel(c[i]) > n) {
            throw std::runtime_error("clausula " + std::to_string(indice + 1) +
                                     ": literal fora do intervalo 1.." + std::to_string(n));
        }
        for (int j = 0; j < i; j++) {
            if (variavel(c[i]) == variavel(c[j])) {
                throw std::runtime_error("clausula " + std::to_string(indice + 1) +
                                         ": variaveis repetidas");
            }
        }
    }
}

}  // namespace

Formula3SAT carregarInstancia(const std::string& arquivo) {
    std::ifstream in(arquivo);
    if (!in) throw std::runtime_error("nao foi possivel abrir " + arquivo);

    Formula3SAT formula;
    int m = -1;
    std::vector<Literal> atual;
    std::string linha;

    while (std::getline(in, linha)) {
        std::istringstream ss(linha);
        std::string token;
        if (!(ss >> token) || token[0] == 'c') continue;
        if (token[0] == '%') break;  // terminador usado nos arquivos do SATLIB

        if (token == "p") {
            std::string tipo;
            if (m != -1 || !(ss >> tipo >> formula.n >> m) || tipo != "cnf" || formula.n < 0 || m < 0) {
                throw std::runtime_error("cabecalho 'p cnf <n> <m>' invalido");
            }
            continue;
        }
        if (m == -1) throw std::runtime_error("literal antes do cabecalho 'p cnf'");

        // Em DIMACS uma cláusula termina em 0 e pode ocupar várias linhas.
        ss.seekg(0);
        Literal l;
        while (ss >> l) {
            if (l != 0) {
                atual.push_back(l);
                continue;
            }
            if (atual.size() != 3) {
                throw std::runtime_error("clausula " + std::to_string(formula.clausulas.size() + 1) +
                                         " nao tem exatamente 3 literais");
            }
            Clausula3 c{atual[0], atual[1], atual[2]};
            validarClausula(c, formula.n, formula.clausulas.size());
            formula.clausulas.push_back(c);
            atual.clear();
        }
        if (!ss.eof()) throw std::runtime_error("token invalido: " + linha);
    }

    if (m == -1) throw std::runtime_error("cabecalho 'p cnf' ausente");
    if (!atual.empty()) throw std::runtime_error("ultima clausula nao termina em 0");
    if (static_cast<int>(formula.clausulas.size()) != m) {
        throw std::runtime_error("cabecalho declara " + std::to_string(m) + " clausulas, arquivo tem " +
                                 std::to_string(formula.clausulas.size()));
    }
    return formula;
}
