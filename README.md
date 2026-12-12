# Max-2-SAT — Redução 3-SAT → Max-2-SAT

Trabalho prático de Projeto e Análise de Algoritmos (Reduções entre Problemas e NP-Completude).
Implementa, em C++17, a redução polinomial de 3-SAT para Max-2-SAT (versão de decisão) e verifica
experimentalmente que ela está correta nos dois sentidos.

## O problema-alvo

**Max-2-SAT:** dada uma fórmula em que cada cláusula tem um ou dois literais, sobre `n2` variáveis, e
um inteiro `k`, existe uma atribuição que satisfaz pelo menos `k` cláusulas?

- Instância: `(n2, clausulas, k)` — ver `InstanciaMax2SAT` em [src/tipos.hpp](src/tipos.hpp).
- Solução: uma atribuição (`Atribuicao`, um `vector<bool>` indexado de 1 a `n2`; a posição 0 não é usada).

## A redução

Redução de Garey, Johnson e Stockmeyer (1976). Cada cláusula `C_i = (a ∨ b ∨ c)` ganha uma variável
nova `d_i` e vira um gadget de 10 cláusulas:

```
(a) (b) (c) (d_i)
(¬a ∨ ¬b) (¬a ∨ ¬c) (¬b ∨ ¬c)
(a ∨ ¬d_i) (b ∨ ¬d_i) (c ∨ ¬d_i)
```

Escolhendo bem `d_i`, o gadget satisfaz 7 cláusulas quando `C_i` é verdadeira e no máximo 6 quando é
falsa; nunca mais que 7. Com `k = 7m`, a fórmula é satisfatível se e somente se a instância é "sim".

- `n2 = n + m` (as variáveis `x_1..x_n` mantêm seus índices e `d_i` é a variável `n + i`).
- O gadget de `C_i` ocupa as cláusulas `[10(i-1), 10i)`.
- A redução roda em tempo linear em `m`.

### Traduções de soluções

- **`ida`**: dada uma atribuição que satisfaz a fórmula, estende com o `d_i` que satisfaz mais
  cláusulas em cada gadget. Todos os gadgets chegam a 7, totalizando `7m = k`.
- **`volta`**: dada uma solução válida, descarta os `d_i`. Como a solução satisfaz pelo menos `7m`
  cláusulas e cada gadget satisfaz no máximo 7, todos satisfazem exatamente 7, o que só ocorre se
  cada `C_i` é verdadeira sob `x_1..x_n`.

## Estrutura

| Arquivo | Conteúdo |
| --- | --- |
| [src/tipos.hpp](src/tipos.hpp) | Tipos: `Formula3SAT`, `InstanciaMax2SAT`, `Atribuicao`, literais no estilo DIMACS |
| [src/formula.hpp](src/formula.hpp) | `carregarInstancia`, `salvarFormula`, `gerarFormulaAleatoria`, `avaliarFormula` (avaliador independente) |
| [src/sat.hpp](src/sat.hpp) | `resolverSAT`: oráculo SAT (DPLL próprio) |
| [src/reducao.hpp](src/reducao.hpp) | `reduzir`, `verificar`, `ida`, `volta`, `contarSatisfeitas` |
| [src/max2sat.hpp](src/max2sat.hpp) | `resolverMax2SAT`: solver exato do alvo (busca com poda) |
| [src/harness.hpp](src/harness.hpp) | `executarProtocolo`: protocolo de validação da Seção 4.2 do enunciado |
| [src/main.cpp](src/main.cpp) | Interface de linha de comando |
| [tests/](tests) | Testes automatizados |
| [instancias/exemplo.cnf](instancias/exemplo.cnf) | Fórmula de exemplo |

Nenhuma biblioteca externa é usada: os oráculos (SAT e Max-2-SAT) também são implementação própria.

### Funções exigidas pelo enunciado

| Enunciado | Implementação |
| --- | --- |
| `carregarInstancia(arquivo)` | `carregarInstancia` em `formula.hpp` |
| `reduzir(instancia)` | `reduzir` em `reducao.hpp` |
| `verificar(instancia, solucao)` | `verificar` em `reducao.hpp` |
| `ida(n, clausulas, instancia, atribuicao)` | `ida(formula, instancia, atribuicao)` |
| `volta(n, clausulas, instancia, solucao)` | `volta(formula, instancia, solucao)` |

`n` e `clausulas` são recebidos juntos na struct `Formula3SAT`.

## Formato de entrada

DIMACS CNF. A fórmula deve respeitar a convenção do enunciado: exatamente três literais por cláusula,
sobre variáveis distintas, todas em `1..n`. Arquivos que violam isso são rejeitados com erro.

```
c exemplo
p cnf 4 3
1 2 -3 0
-1 3 4 0
-2 -3 -4 0
```

## Compilar e executar

Requer `g++` (C++17) e `make`.

```sh
make            # gera build/max2sat
make test       # compila e roda todos os testes
make clean
```

Comandos do programa:

```sh
build/max2sat gerar <n> <m> <semente> <saida.cnf>      # gera fórmula 3-CNF aleatória
build/max2sat mostrar <formula.cnf>                    # imprime a fórmula
build/max2sat sat <formula.cnf>                        # SAT/UNSAT com atribuição
build/max2sat reduzir <formula.cnf>                    # imprime (n2, clausulas, k)
build/max2sat harness <n> <m> <quantidade> <semente>   # roda o protocolo em fórmulas aleatórias
```

Exemplo:

```sh
build/max2sat reduzir instancias/exemplo.cnf
build/max2sat harness 10 43 10 1
```

O `harness` usa as sementes `semente`, `semente + 1`, ... e retorna código de saída diferente de zero
se alguma fórmula falhar em alguma etapa.

## Validação experimental

Para cada fórmula, `executarProtocolo` executa:

1. Classifica a fórmula com o oráculo SAT (satisfatível ou não).
2. Reduz: `I = reduzir(φ)`.
3. Resolve `I` de forma exata com `resolverMax2SAT`.
4. Confere a equivalência: o alvo responde "sim" se e somente se `φ` é satisfatível (inclui o caso
   insatisfatível, em que deve responder "não").
5. **Ida:** se `φ` é satisfatível, `ida` aplicada à atribuição do oráculo produz solução aceita por
   `verificar`.
6. **Volta:** se `I` tem solução, `volta` aplicada à solução do solver produz uma atribuição que
   satisfaz `φ`, conferida por `avaliarFormula`, que não depende da redução nem dos solvers.

### Testes (`make test`)

- [tests/teste_formula.cpp](tests/teste_formula.cpp): leitura, validação de entrada, gerador e avaliador.
- [tests/teste_sat.cpp](tests/teste_sat.cpp): oráculo SAT contra força bruta.
- [tests/teste_reducao.cpp](tests/teste_reducao.cpp): formato da instância, gadgets e equivalência
  por força bruta em fórmulas pequenas.
- [tests/teste_protocolo.cpp](tests/teste_protocolo.cpp): `verificar`, solver do alvo contra força
  bruta, `ida`/`volta` e o protocolo completo em 60 fórmulas aleatórias (pelo menos 10 SAT e 10 UNSAT,
  com razão m/n de 2 a 8, cobrindo os dois lados da transição SAT/UNSAT).

### Solver do alvo

`resolverMax2SAT` decide as variáveis na ordem em que aparecem nas cláusulas e poda o ramo quando o
número de cláusulas já falsificadas mais um limite inferior das restantes excede o orçamento
(`total - k`). O limite inferior combina:

- mínimo por força bruta em blocos pequenos de cláusulas totalmente livres;
- cláusulas unitárias residuais: para cada variável livre, `min(positivas, negativas)` cláusulas
  falham qualquer que seja o valor escolhido.

Desempenho observado: fórmulas com `n` até 12 e `m/n ≈ 5` levam cerca de 0,3 s cada. A partir de
`n = 14` o tempo cresce rapidamente, por isso o gargalo do harness é o solver do alvo, como previsto
no enunciado.
