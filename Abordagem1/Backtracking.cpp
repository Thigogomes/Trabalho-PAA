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
#include <limits>
#include <vector>

using namespace std;

// id preserva a posição original da caixa após ordenar por valor/peso
struct Item {
    long long w, v;
    int id;
};

int n;                  // quantidade de caixas
long long W;            // capacidade da mochila
vector<Item> items;
vector<char> taken;     // marca o que foi pego no caminho atual
vector<char> bestTaken; // cópia do taken da melhor solução achada
long long best = 0;
unsigned long long explored = 0;
unsigned long long pruned = 0;

long double upperBound(int level, long long weight, long long value) {
    long long room = W - weight;
    long double bound = static_cast<long double>(value);

    for (int i = level; i < n; ++i) {
        const Item& it = items[i];
        if (it.v <= 0) continue;

        if (it.w <= room) {
            room -= it.w;
            bound += static_cast<long double>(it.v);
        } else {
            if (room > 0 && it.w > 0) {
                bound += static_cast<long double>(it.v) * room / it.w;
            }
            break;
        }
    }

    return bound;
}

void backtrack(int level, long long weight, long long value) {
    ++explored;

    if (value > best) {
        best = value;
        bestTaken = taken;
    }

    if (level == n) return;

    if (upperBound(level, weight, value) <= static_cast<long double>(best)) {
        ++pruned;
        return;
    }

    const Item& it = items[level];

    if (weight + it.w <= W) {
        taken[level] = 1;
        backtrack(level + 1, weight + it.w, value + it.v);
        taken[level] = 0;
    } else {
        ++pruned;
    }

    backtrack(level + 1, weight, value);
}

int main() {
    if (!(cin >> n >> W)) {
        return 1;
    }

    items.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> items[i].w >> items[i].v;
        items[i].id = i;
    }

    auto t0 = chrono::steady_clock::now();
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        long double ratioA = a.w == 0
                                 ? (a.v > 0 ? numeric_limits<long double>::infinity()
                                            : -numeric_limits<long double>::infinity())
                                 : static_cast<long double>(a.v) / a.w;
        long double ratioB = b.w == 0
                                 ? (b.v > 0 ? numeric_limits<long double>::infinity()
                                            : -numeric_limits<long double>::infinity())
                                 : static_cast<long double>(b.v) / b.w;
        if (ratioA != ratioB) return ratioA > ratioB;
        return a.id < b.id;
    });

    taken.assign(n, 0);
    bestTaken.assign(n, 0);

    backtrack(0, 0, 0);
    auto t1 = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(t1 - t0).count();

    vector<int> chosen;
    long long totalW = 0;
    for (int i = 0; i < n; ++i)
        if (bestTaken[i]) {
            chosen.push_back(items[i].id + 1);
            totalW += items[i].w;
        }
    sort(chosen.begin(), chosen.end());

    cout << "Valor otimo: " << best << "\n";
    cout << "Peso total: " << totalW << " / " << W << "\n";
    cout << "Caixas: ";
    for (int id : chosen) cout << id << ' ';
    cout << "\nNos explorados: " << explored << "\nNos podados: " << pruned
         << "\nTempo (ms): " << ms << "\n";
    return 0;
}
