// Mochila 0/1 - Abordagem 2: Branch-and-Bound (best-first com limite fracionário)
/*
 * COMO RODAR O PROGRAMA
 *
 * Passo 1: Preencha o arquivo entrada.txt (e salve) no formato:
 *            N W
 *            peso1 valor1
 *            peso2 valor2
 *            ...
 *          Exemplo:
 *            4 7
 *            3 12
 *            4 10
 *            2 7
 *            1 4
 *
 * Passo 2: Compile o código:
 *            g++ -std=c++17 -O2 -o branch_and_bound Branch-and-Bound.cpp
 *
 * Passo 3: Execute o programa:
 *            ./branch_and_bound < entrada.txt
 *
 * Passo 4: Veja o resultado no terminal (valor ótimo, caixas escolhidas,
 *          nós explorados, nós podados e tempo).
 */

#include <algorithm>
#include <chrono>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

/*
Representa uma caixa: peso, valor e o índice original. 
O id é necessário porque os itens serão reordenados, e no final você precisa dizer quais caixas (pelo número da entrada) foram escolhidas.
*/
struct Item {
    long long w, v;
    int id; 
};

//Representa um nó da árvore de busca, ou seja, uma decisão parcial:
struct Node {
    int level;          // level: quantos itens já foram decididos (o próximo é o item level);
    long long weight;   // weight e value: peso e valor acumulados pelos itens já incluídos;
    long long value;    
    double bound;       // bound: limite superior do melhor valor que esse ramo ainda pode atingir;
    vector<char> taken; // decisões x_i já tomadas (ordem ordenada)
};

/*
Comparador da fila de prioridade. Como o priority_queue do C++ é um max-heap, o nó com maior bound fica no topo. 
Isso implementa a estratégia best-first: expandir primeiro o ramo mais promissor.
*/
struct ByBound {
    bool operator()(const Node& a, const Node& b) const { return a.bound < b.bound; }
};

/*
Calcula uma estimativa otimista do que o ramo pode render, resolvendo uma versão relaxada do problema 
em que se pode levar fração de uma caixa.
*/
double upperBound(const vector<Item>& it, int level, long long weight,
                  long long value, long long W) {
    if (weight > W) return -1; //Se weight > W, o nó é inviável e retorna -1.
    double bound = static_cast<double>(value);
    long long room = W - weight; //Começa com o valor já acumulado e a folga room = W - weight.
    int n = static_cast<int>(it.size());
    for (int i = level; i < n; ++i) { //Percorre os itens restantes (do level em diante), já ordenados por v/w decrescente
        if (it[i].w <= room) { //Se couber inteiro, leva o item inteiro
            room -= it[i].w;
            bound += it[i].v;
        } else { //Se não couber inteiro, leva a fração que couber
            bound += static_cast<double>(it[i].v) * room / it[i].w;
            break;
        }
    }
    return bound;
}

int main() {
    int n; 
    long long W; 
    if (!(cin >> n >> W)) return 1; 
    vector<Item> items(n); 
    for (int i = 0; i < n; ++i) { 
        cin >> items[i].w >> items[i].v;
        items[i].id = i;
    }

    auto t0 = chrono::steady_clock::now(); // marca o tempo de início da execução

    // Ordena por razão valor/peso decrescente (comparação sem divisão)
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.v * b.w > b.v * a.w;
    });

    long long best = 0; //O melhor valor viável encontrado até agora (começa em 0, que equivale a não levar nada)
    vector<char> bestTaken(n, 0); //As decisões que produziram best
    long long explored = 0, pruned = 0; //Contadores para a análise experimental do relatório.

    priority_queue<Node, vector<Node>, ByBound> pq;
    Node root{0, 0, 0, upperBound(items, 0, 0, 0, W), vector<char>(n, 0)};
    pq.push(root);

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        ++explored;

        // Poda por limite: nem o melhor caso deste nó supera a incumbente
        if (cur.bound <= static_cast<double>(best)) {
            ++pruned;
            continue;  // best-first: todos os demais nós têm limite <= este
        }
        if (cur.level == n) continue;

        const Item& it = items[cur.level];

        // Filho 1: incluir o item (somente se for viável)
        if (cur.weight + it.w <= W) {
            Node in = cur;
            in.level++;
            in.weight += it.w;
            in.value += it.v;
            in.taken[cur.level] = 1;
            if (in.value > best) {
                best = in.value;
                bestTaken = in.taken;
            }
            in.bound = upperBound(items, in.level, in.weight, in.value, W);
            if (in.bound > static_cast<double>(best)) pq.push(in);
            else ++pruned;
        }

        // Filho 2: não incluir o item
        Node out = cur;
        out.level++;
        out.bound = upperBound(items, out.level, out.weight, out.value, W);
        if (out.bound > static_cast<double>(best)) pq.push(out);
        else ++pruned;
    }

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