# Trabalho de Pesquisa: Selecao de Cargas para uma Transportadora

## Integrantes do grupo

- Daniel Pedrosa Collina
- Felipe Gabriel de Carvalho
- Felipe Silva Barros
- Gustavo Henrique dos Santos Dias
- Igor Gomes Silva Rattes
- Julia Guerra Ferreira
- Thiago Henrique Gomes Feliciano

Este repositorio implementa duas abordagens exatas para o problema proposto no
enunciado da atividade. O cenario e o de uma transportadora que precisa
selecionar caixas para uma viagem intermunicipal em um caminhao bau, respeitando
a capacidade maxima de carga do veiculo. As abordagens resolvem a mesma
instancia e permitem comparar o desempenho dos metodos.

## Problema e modelo matematico

Ha `N` caixas no galpao. Cada caixa `i` tem peso inteiro positivo `w_i`, em
quilogramas, e gera um valor de frete inteiro positivo `v_i`, em reais, caso
seja transportada. O caminhao tem capacidade maxima `W`, em quilogramas.
Cada caixa deve ser levada inteira ou permanecer no galpao: nao e permitido
transportar somente uma fracao dela.

Define-se `x_i = 1` se a caixa `i` for embarcada e `x_i = 0` caso contrario.
O objetivo e maximizar o faturamento total da viagem sem ultrapassar a
capacidade do caminhao:

```text
maximizar   F = soma(v_i * x_i), para i = 1..N
sujeito a   soma(w_i * x_i) <= W
            x_i pertence a {0, 1}, para todo i
```

Essa e a formulacao classica da Mochila 0/1 aplicada a selecao de cargas.
No codigo, `n` representa `N`; os programas leem a entrada da entrada padrao
e nao fazem validacao completa de entradas malformadas.

## Abordagens implementadas

### Abordagem 1: Backtracking (busca em profundidade com poda de viabilidade)

Implementada em [`Abordagem1/Backtracking.cpp`](Abordagem1/Backtracking.cpp).
Percorre em profundidade uma arvore de decisoes, considerando para cada caixa
os ramos de embarcar ou deixar no galpao. Um ramo de embarque e descartado
quando o peso total da carga ultrapassaria `W`. Essa poda por viabilidade
mantem a otimalidade, mas nao estima o faturamento que ainda pode ser obtido
com as caixas restantes.

- **Complexidade de tempo no pior caso:** `O(2^N)`.
- **Espaco auxiliar:** `O(n)`, incluindo as decisoes armazenadas e a pilha
  recursiva.
- **Contador de podas:** conta ramos de inclusao descartados por exceder a
  capacidade.

### Abordagem 2: Branch-and-Bound

Implementada em
[`Abordagem2/Branch-and-Bound.cpp`](Abordagem2/Branch-and-Bound.cpp).
Antes da busca, ordena as caixas por razao frete/peso decrescente. Mantem os
nos parciais em uma fila de prioridade e expande primeiro o no com maior
limite superior estimado (estrategia best-first). O limite e calculado pela
relaxacao fracionaria da mochila: para estimar o faturamento, permite
temporariamente levar uma fracao da proxima caixa. Essa fracao e apenas parte
do calculo do limite; as solucoes produzidas continuam respeitando o enunciado
e selecionam cada caixa inteira ou nao a selecionam. Nos cujo limite nao supera
o melhor faturamento viavel conhecido sao descartados.

- **Complexidade de tempo no pior caso:** exponencial; a busca pode examinar
  `O(2^N)` nos e calcular um limite em `O(N)` por no, resultando em um limite
  superior de `O(N * 2^N)`, alem da ordenacao inicial.
- **Uso de memoria:** pode crescer exponencialmente, pois a fila de prioridade
  pode manter muitos nos; cada no tambem armazena um vetor de decisoes.
- **Contador de podas:** conta nos descartados pelo limite e filhos que nao
  sao inseridos na fila por nao superarem a melhor solucao atual.

A eficacia do Branch-and-Bound depende da qualidade do limite e dos dados da
instancia; no pior caso, nao elimina o crescimento exponencial. Os contadores
de nos podados das duas implementacoes tem definicoes diferentes e nao devem
ser comparados isoladamente como se medissem a mesma operacao.

### Tipos numericos

Pesos das caixas, capacidade do caminhao, valores de frete e somas usam
`long long`, que possui pelo menos 64 bits no padrao C++. Em implementacoes
usuais, isso oferece uma faixa maior que `int` e reduz o risco de overflow ao
acumular quilogramas e reais em instancias maiores. Isso nao elimina o risco:
os dados e resultados intermediarios precisam caber na faixa do tipo. Na
comparacao de razoes frete/peso do Branch-and-Bound, os produtos cruzados
tambem precisam caber em `long long`.

## Formato de entrada

A primeira linha contem `N` (quantidade de caixas) e `W` (capacidade do
caminhao em quilogramas). Cada uma das `N` linhas seguintes contem `w_i v_i`:
peso da caixa em quilogramas e valor de frete em reais. Os indices das caixas
exibidos na saida comecam em 1.

```text
4 7
3 12
4 10
2 7
1 4
```

Um exemplo pronto esta em [`casos_teste/exemplo_pequeno.txt`](casos_teste/exemplo_pequeno.txt).

## Compilacao e execucao

Os comandos abaixo devem ser executados a partir da raiz do repositorio e
requerem um compilador `g++` com suporte a C++17.

### Windows (PowerShell)

Compile a abordagem desejada e passe o arquivo de entrada pelo pipeline:

```powershell
g++ -std=c++17 -O2 .\Abordagem1\Backtracking.cpp -o .\backtracking.exe
Get-Content .\casos_teste\exemplo_pequeno.txt | .\backtracking.exe
```

Para executar a segunda abordagem, troque o caminho do fonte e o nome do
executavel:

```powershell
g++ -std=c++17 -O2 .\Abordagem2\Branch-and-Bound.cpp -o .\branch-and-bound.exe
Get-Content .\casos_teste\exemplo_pequeno.txt | .\branch-and-bound.exe
```

### Linux e macOS

```sh
g++ -std=c++17 -O2 Abordagem1/Backtracking.cpp -o backtracking
./backtracking < casos_teste/exemplo_pequeno.txt

g++ -std=c++17 -O2 Abordagem2/Branch-and-Bound.cpp -o branch-and-bound
./branch-and-bound < casos_teste/exemplo_pequeno.txt
```

Os dois programas exibem o faturamento otimo da viagem (em reais), as caixas
embarcadas, o peso total da carga (em quilogramas), contagens de nos e o tempo
medido em milissegundos. A medicao do Backtracking abrange a busca recursiva;
a do Branch-and-Bound inclui a ordenacao e a busca.

## Execucao dos casos de teste

O `Makefile` e o script `run_timeout_cases.sh` sao voltados a ambientes
Unix-like com `make`, `timeout` e ferramentas comuns de linha de comando.
Consulte as variaveis e alvos do `Makefile` para selecionar fonte, diretorio
de casos e limite por caso. Os casos e seus valores de referencia estao em
[`casos_teste/`](casos_teste).
