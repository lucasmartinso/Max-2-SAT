#include "max2sat.hpp"

#include <algorithm>
#include <cstdint>
#include <map>

namespace {

// tamanho máximo de cada bloco usado na poda
constexpr int MAX_VARIAVEIS_POR_BLOCO = 8;

// Busca com backtracking e poda
class Busca {
public:
    explicit Busca(const InstanciaMax2SAT& instancia) : inst_(instancia), atrib_(instancia.n2 + 1, false) {
        ordenarVariaveis();
        calcularLimitesInferiores();
    }

    std::optional<Atribuicao> resolver() {
        // quantas cláusulas podem ficar falsas
        orcamento_ = static_cast<int>(inst_.clausulas.size()) - inst_.k;
        if (orcamento_ < 0) return std::nullopt;
        if (buscar(0, 0)) return atrib_;
        return std::nullopt;
    }

private:
    const InstanciaMax2SAT& inst_;
    Atribuicao atrib_;
    int orcamento_ = 0;
    std::vector<int> ordem_;                    // ordem em que as variáveis são testadas
    std::vector<int> posicao_;                  // posição de cada variável na ordem (-1 se não usada)
    std::vector<int> primeira_, ultima_;        // primeira e última posição de cada cláusula
    std::vector<std::vector<int>> porUltima_;   // cláusulas que terminam em cada posição
    std::vector<int> limiteInferior_;           // mínimo de falsas entre as cláusulas ainda livres
    std::vector<std::vector<int>> parciais_;    // cláusulas parcialmente atribuídas em cada posição
    std::vector<int> positivas_, negativas_;    // contadores usados na poda
    std::vector<int> unitarias_;                // cláusulas de um literal só
    std::vector<int> visto_;                    // para não somar a mesma variável duas vezes
    int marca_ = 0;

    // ordena as variáveis pela ordem em que aparecem e prepara as listas
    void ordenarVariaveis() {
        posicao_.assign(inst_.n2 + 1, -1);
        for (const auto& c : inst_.clausulas) {
            for (Literal l : c) {
                if (posicao_[variavel(l)] < 0) {
                    posicao_[variavel(l)] = static_cast<int>(ordem_.size());
                    ordem_.push_back(variavel(l));
                }
            }
        }
        const int total = static_cast<int>(inst_.clausulas.size());
        primeira_.assign(total, 0);
        ultima_.assign(total, 0);
        porUltima_.assign(ordem_.size() + 1, {});
        for (int j = 0; j < total; j++) {
            int menor = static_cast<int>(ordem_.size()), maior = -1;
            for (Literal l : inst_.clausulas[j]) {
                menor = std::min(menor, posicao_[variavel(l)]);
                maior = std::max(maior, posicao_[variavel(l)]);
            }
            primeira_[j] = menor;
            ultima_[j] = maior;
            porUltima_[maior].push_back(j);
        }
        parciais_.assign(ordem_.size() + 1, {});
        positivas_.assign(inst_.n2 + 1, 0);
        negativas_.assign(inst_.n2 + 1, 0);
        visto_.assign(inst_.n2 + 1, 0);
        for (int j = 0; j < total; j++) {
            if (inst_.clausulas[j].size() == 1) unitarias_.push_back(j);
            for (int p = primeira_[j] + 1; p <= ultima_[j]; p++) parciais_[p].push_back(j);
        }
    }

    // testa todas as atribuições do bloco e devolve o menor número de cláusulas falsas
    int minimoDoBloco(const std::vector<int>& bloco) const {
        std::map<int, int> local;
        for (int j : bloco) {
            for (Literal l : inst_.clausulas[j]) local.emplace(variavel(l), static_cast<int>(local.size()));
        }
        int melhor = static_cast<int>(bloco.size());
        for (std::uint32_t bits = 0; bits < (1u << local.size()) && melhor > 0; bits++) {
            int falsas = 0;
            for (int j : bloco) {
                bool satisfeita = false;
                for (Literal l : inst_.clausulas[j]) {
                    bool valor = (bits >> local[variavel(l)]) & 1;
                    if (l < 0) valor = !valor;
                    if (valor) satisfeita = true;
                }
                if (!satisfeita) falsas++;
            }
            melhor = std::min(melhor, falsas);
        }
        return melhor;
    }

    // para cada posição, divide as cláusulas livres em blocos e soma o mínimo de cada um
    void calcularLimitesInferiores() {
        const int total = static_cast<int>(inst_.clausulas.size());
        limiteInferior_.assign(ordem_.size() + 1, 0);
        for (int p = 0; p <= static_cast<int>(ordem_.size()); p++) {
            std::vector<int> bloco;
            std::map<int, int> variaveis;
            int soma = 0;
            for (int j = 0; j < total; j++) {
                if (primeira_[j] < p) continue;
                std::map<int, int> com = variaveis;
                for (Literal l : inst_.clausulas[j]) com.emplace(variavel(l), 0);
                if (!bloco.empty() && static_cast<int>(com.size()) > MAX_VARIAVEIS_POR_BLOCO) {
                    soma += minimoDoBloco(bloco);
                    bloco.clear();
                    com.clear();
                    for (Literal l : inst_.clausulas[j]) com.emplace(variavel(l), 0);
                }
                bloco.push_back(j);
                variaveis = std::move(com);
            }
            if (!bloco.empty()) soma += minimoDoBloco(bloco);
            limiteInferior_[p] = soma;
        }
    }

    // Estima quantas cláusulas ainda vão ser falsas, sem passar do valor real.
    // Se uma variável livre aparece sozinha como x em algumas cláusulas e como ~x
    // em outras, pelo menos o menor dos dois grupos vai ficar falso.
    // somaA: blocos livres + cláusulas parciais
    // somaB: cláusulas parciais + cláusulas unitárias
    // Devolve a maior das duas.
    int limiteRestante(int p) {
        std::vector<int> tocadas;
        for (int j : parciais_[p]) {
            bool satisfeita = false;
            Literal livre = 0;
            for (Literal l : inst_.clausulas[j]) {
                if (posicao_[variavel(l)] < p) {
                    if (valorLiteral(l, atrib_)) satisfeita = true;
                } else {
                    livre = l;
                }
            }
            if (satisfeita || livre == 0) continue;
            if (livre > 0) {
                positivas_[variavel(livre)]++;
            } else {
                negativas_[variavel(livre)]++;
            }
            tocadas.push_back(variavel(livre));
        }
        int somaA = 0;
        ++marca_;
        for (int v : tocadas) {
            if (visto_[v] == marca_) continue;
            visto_[v] = marca_;
            somaA += std::min(positivas_[v], negativas_[v]);
        }
        for (int j : unitarias_) {
            const Literal l = inst_.clausulas[j][0];
            if (posicao_[variavel(l)] < p) continue;
            if (l > 0) {
                positivas_[variavel(l)]++;
            } else {
                negativas_[variavel(l)]++;
            }
            tocadas.push_back(variavel(l));
        }
        int somaB = 0;
        for (int v : tocadas) {
            somaB += std::min(positivas_[v], negativas_[v]);
            // zera para a próxima chamada e para não contar de novo
            positivas_[v] = 0;
            negativas_[v] = 0;
        }
        return std::max(limiteInferior_[p] + somaA, somaB);
    }

    // p = posição atual, falsas = cláusulas que já ficaram falsas
    bool buscar(int p, int falsas) {
        if (falsas + limiteRestante(p) > orcamento_) return false;
        if (p == static_cast<int>(ordem_.size())) return true;
        const int v = ordem_[p];
        for (bool valor : {true, false}) {
            atrib_[v] = valor;
            int novas = falsas;
            for (int j : porUltima_[p]) {
                bool satisfeita = false;
                for (Literal l : inst_.clausulas[j]) {
                    if (valorLiteral(l, atrib_)) satisfeita = true;
                }
                if (!satisfeita) novas++;
            }
            if (buscar(p + 1, novas)) return true;
        }
        atrib_[v] = false;
        return false;
    }
};

}  // namespace

std::optional<Atribuicao> resolverMax2SAT(const InstanciaMax2SAT& instancia) {
    return Busca(instancia).resolver();
}