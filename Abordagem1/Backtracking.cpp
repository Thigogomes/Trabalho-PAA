// Trabalho PAA - Mochila 0/1 - Abordagem 1: Backtracking (DFS com poda de viabilidade)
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

#include <chrono>
#include <iostream>
#include <vector>

using namespace std;

struct Item {
    long long w, v;
};

int n;                   // quantidade de caixas
long long W;             // capacidade do caminhao
vector<Item> items;      // caixas, na ordem da entrada (sem reordenar)
vector<char> X;          // decisoes do caminho atual (x_i)
vector<char> OptX;       // decisoes da melhor solucao encontrada
long long OptP = 0;      // valor da melhor solucao
unsigned long long explored = 0;  // nos visitados
unsigned long long pruned = 0;    // ramos "incluir" descartados por inviabilidade

// KNAPSACK2(l, CurW): decide sobre a caixa l.
// CurP acumula a soma de v_i * x_i, para nao recalcular em cada folha.
void knapsack2(int l, long long curW, long long curP) {
    ++explored;

    // Folha: solucao completa. Atualiza o melhor valor, se for o caso.
    if (l == n) {
        if (curP > OptP) {
            OptP = curP;
            OptX = X;
        }
        return;
    }

    // Poda de viabilidade: o ramo x_l = 1 so existe se a caixa couber (C_l = {1, 0}).
    if (curW + items[l].w <= W) {
        X[l] = 1;
        knapsack2(l + 1, curW + items[l].w, curP + items[l].v);
        X[l] = 0;
    } else {
        ++pruned;   // C_l = {0}
    }

    // Ramo x_l = 0 (sempre viavel)
    knapsack2(l + 1, curW, curP);
}

int main() {
    if (!(cin >> n >> W)) return 1;

    items.resize(n);
    for (int i = 0; i < n; ++i) cin >> items[i].w >> items[i].v;

    X.assign(n, 0);
    OptX.assign(n, 0);

    auto t0 = chrono::steady_clock::now();
    knapsack2(0, 0, 0);   // primeira chamada: l = CurW = 0
    auto t1 = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(t1 - t0).count();

    long long totalW = 0;
    cout << "Valor otimo: " << OptP << "\n";
    cout << "Caixas: ";
    for (int i = 0; i < n; ++i)
        if (OptX[i]) {
            cout << i + 1 << ' ';
            totalW += items[i].w;
        }
    cout << "\nPeso total: " << totalW << " / " << W;
    cout << "\nNos explorados: " << explored << "\nNos podados: " << pruned
         << "\nTempo (ms): " << ms << "\n";
    return 0;
}