#pragma once

#include <iostream>

// Mini-framework de testes: CHECA registra a falha e segue em frente, para
// que uma execução mostre todas as verificações que quebraram.
inline int falhas = 0;

#define CHECA(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::cerr << __FILE__ << ':' << __LINE__ << ": falhou " #cond "\n"; \
            falhas++;                                                        \
        }                                                                    \
    } while (0)

inline int relatarFalhas(const char* nomeDoTeste) {
    if (falhas > 0) {
        std::cerr << nomeDoTeste << ": " << falhas << " verificacao(oes) falharam\n";
        return 1;
    }
    std::cout << nomeDoTeste << ": todos os testes passaram\n";
    return 0;
}
