#include "sat.hpp"

#include <vector>

namespace {

enum class Valor : signed char { Indefinido, Falso, Verdadeiro };

class Dpll {
public:
    explicit Dpll(const Formula3SAT& formula) : formula_(formula), valor_(formula.n + 1, Valor::Indefinido) {}

    bool buscar() {
        const std::size_t marca = trilha_.size();
        Literal escolha = 0;
        if (!propagar(escolha)) {
            desfazerAte(marca);
            return false;
        }
        if (escolha == 0) return true;  // todas as cláusulas satisfeitas

        for (Literal l : {escolha, -escolha}) {
            const std::size_t antes = trilha_.size();
            atribuir(l);
            if (buscar()) return true;
            desfazerAte(antes);
        }
        desfazerAte(marca);
        return false;
    }

    Atribuicao atribuicao() const {
        Atribuicao a(formula_.n + 1, false);
        for (int v = 1; v <= formula_.n; v++) a[v] = valor_[v] == Valor::Verdadeiro;
        return a;
    }

private:
    Valor valorDe(Literal l) const {
        Valor v = valor_[variavel(l)];
        if (v == Valor::Indefinido || l > 0) return v;
        return v == Valor::Verdadeiro ? Valor::Falso : Valor::Verdadeiro;
    }

    void atribuir(Literal l) {
        valor_[variavel(l)] = l > 0 ? Valor::Verdadeiro : Valor::Falso;
        trilha_.push_back(variavel(l));
    }

    void desfazerAte(std::size_t tamanho) {
        while (trilha_.size() > tamanho) {
            valor_[trilha_.back()] = Valor::Indefinido;
            trilha_.pop_back();
        }
    }

    // Aplica cláusulas unitárias até não haver mais nenhuma. Devolve false se
    // alguma cláusula ficou com todos os literais falsos. Sem conflito,
    // `escolha` recebe um literal livre de uma das cláusulas pendentes com
    // menos literais livres, ou 0 se não restar cláusula pendente.
    bool propagar(Literal& escolha) {
        bool mudou = true;
        while (mudou) {
            mudou = false;
            escolha = 0;
            int menosLivres = 4;
            for (const Clausula3& c : formula_.clausulas) {
                int livres = 0;
                Literal livre = 0;
                bool satisfeita = false;
                for (Literal l : c) {
                    Valor v = valorDe(l);
                    if (v == Valor::Verdadeiro) {
                        satisfeita = true;
                        break;
                    }
                    if (v == Valor::Indefinido) {
                        livres++;
                        livre = l;
                    }
                }
                if (satisfeita) continue;
                if (livres == 0) return false;
                if (livres == 1) {
                    atribuir(livre);
                    mudou = true;
                } else if (livres < menosLivres) {
                    menosLivres = livres;
                    escolha = livre;
                }
            }
        }
        return true;
    }

    const Formula3SAT& formula_;
    std::vector<Valor> valor_;
    std::vector<int> trilha_;  // variáveis atribuídas, na ordem, para desfazer
};

}  // namespace

std::optional<Atribuicao> resolverSAT(const Formula3SAT& formula) {
    Dpll dpll(formula);
    if (!dpll.buscar()) return std::nullopt;
    return dpll.atribuicao();
}
