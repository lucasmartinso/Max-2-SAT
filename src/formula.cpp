#include "formula.hpp"

#include <fstream>
#include <random>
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

void salvarFormula(const Formula3SAT& formula, const std::string& arquivo) {
    std::ofstream out(arquivo);
    if (!out) throw std::runtime_error("nao foi possivel escrever " + arquivo);
    out << "p cnf " << formula.n << ' ' << formula.clausulas.size() << '\n';
    for (const Clausula3& c : formula.clausulas) {
        out << c[0] << ' ' << c[1] << ' ' << c[2] << " 0\n";
    }
}

Formula3SAT gerarFormulaAleatoria(int n, int m, std::uint32_t semente) {
    if (n < 3) throw std::invalid_argument("sao necessarias pelo menos 3 variaveis");
    if (m < 0) throw std::invalid_argument("numero de clausulas negativo");

    std::mt19937 rng(semente);
    std::uniform_int_distribution<int> sorteiaVar(1, n);
    std::bernoulli_distribution negado(0.5);

    Formula3SAT formula;
    formula.n = n;
    formula.clausulas.reserve(m);
    for (int i = 0; i < m; i++) {
        Clausula3 c{};
        for (int j = 0; j < 3; j++) {
            int v;
            do {
                v = sorteiaVar(rng);
            } while ((j > 0 && v == variavel(c[0])) || (j > 1 && v == variavel(c[1])));
            c[j] = negado(rng) ? -v : v;
        }
        formula.clausulas.push_back(c);
    }
    return formula;
}

bool avaliarFormula(const Formula3SAT& formula, const Atribuicao& atrib) {
    if (static_cast<int>(atrib.size()) != formula.n + 1) {
        throw std::invalid_argument("atribuicao deve ter tamanho n + 1");
    }
    for (const Clausula3& c : formula.clausulas) {
        if (!valorLiteral(c[0], atrib) && !valorLiteral(c[1], atrib) && !valorLiteral(c[2], atrib)) {
            return false;
        }
    }
    return true;
}
