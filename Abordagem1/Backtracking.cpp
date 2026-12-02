// Trabalho PAA - Mochila 0/1 resolvida com backtracking
//
// Para testar:
//   g++ -std=c++17 -O2 -o backtracking Backtracking.cpp
//   ./backtracking < entrada.txt
//
// O entrada.txt tem na primeira linha N e W (quantidade de caixas e capacidade),
// e depois uma linha "peso valor" pra cada caixa. Ex:
//   4 7
//   3 12
//   4 10
//   2 7
//   1 4

#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>

using namespace std;

// cada caixa tem só peso e valor; como eu não reordeno nada aqui,
// a posição no vetor já serve de identificador
struct Item {
    long long w, v;
};

int n;                  // quantidade de caixas
long long W;            // capacidade da mochila
vector<Item> items;
vector<char> taken;     // marca o que foi pego no caminho atual
vector<char> bestTaken; // cópia do taken da melhor solução achada
long best = 0;     // começa em 0 porque "não levar nada" já é válido
long explored = 0; // contadores só pra estatística no final
long pruned = 0;

// level = índice do item que vamos decidir agora
// weight/value = soma dos itens que já entraram na mochila
void backtrack(int level, long weight, long value) {
    ++explored;

    // qualquer nó da árvore já é uma solução válida (os que não couberam
    // nem chegam aqui), então dá pra comparar com o melhor direto
    if (value > best) {
        best = value;
        bestTaken = taken;
    }

    if (level == n) return; // acabaram os itens

    const Item& it = items[level];

    // tenta colocar o item, mas só se ainda couber
    if (weight + it.w <= W) {
        taken[level] = 1;
        backtrack(level + 1, weight + it.w, value + it.v);
        taken[level] = 0; // desfaz pra testar o outro ramo
    } else {
        ++pruned; // não coube, esse ramo inteiro morre aqui
    }

    // agora o ramo sem o item
    backtrack(level + 1, weight, value);
}

int main() {
    if (!(cin >> n >> W)) {
        return 1;
    }

    items.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> items[i].w >> items[i].v;
    }

    taken.assign(n, 0);
    bestTaken.assign(n, 0);

    // cronometra só a busca, sem contar a leitura
    auto t0 = chrono::steady_clock::now();
    backtrack(0, 0, 0);
    auto t1 = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(t1 - t0).count();

    vector<int> chosen;
    long long totalW = 0;
    for (int i = 0; i < n; ++i)
        if (bestTaken[i]) {
            chosen.push_back(i + 1); // +1 pra mostrar igual na entrada
            totalW += items[i].w;
        }

    cout << "Valor otimo: " << best << "\n";
    cout << "Peso total: " << totalW << " / " << W << "\n";
    cout << "Caixas: ";
    for (int id : chosen) cout << id << ' ';
    cout << "\nNos explorados: " << explored << "\nNos podados: " << pruned
         << "\nTempo (ms): " << ms << "\n";
    return 0;
}
