#!/usr/bin/env bash

set -u

source_report="resultados_bt.txt"
report="resultados_bt_reteste_5min.txt"
binary="Abordagem1/Backtracking_bin"

g++ -std=c++17 -O2 -o "$binary" Abordagem1/Backtracking.cpp || exit 1

mapfile -t names < <(awk '$5 == "TIMEOUT" { print $1 }' "$source_report")
total=${#names[@]}
ok=0
wrong=0
timeouts=0
errors=0

{
    echo "Reteste dos casos TIMEOUT - Abordagem1/Backtracking.cpp"
    echo "Data: $(date '+%d/%m/%Y %H:%M:%S') | Limite por caso: 300s"
    echo
    printf "%-30s %4s %8s %10s %-8s %14s %14s %12s\n" \
        "Arquivo" "N" "Valor" "Gabarito" "Status" "Nos explor." "Nos podados" "Tempo (ms)"
    printf '%s\n' "-----------------------------------------------------------------------------------------------------------------------"
} > "$report"

echo "Casos selecionados: $total"
i=0
for name in "${names[@]}"; do
    i=$((i + 1))
    file="casos_teste/$name"
    n=$(head -n1 "$file" | awk '{print $1}')
    gab=$(awk -F, -v a="$name" '$1 == a { print $4 }' casos_teste/gabarito.csv)
    echo "[$i/$total] Iniciando $name (N=$n), limite 300s"

    saida=$(timeout -k 5s 300s "./$binary" < "$file" 2>/dev/null)
    rc=$?
    valor=$(printf '%s\n' "$saida" | awk -F': ' '/^Valor otimo/ {print $2}')
    nos=$(printf '%s\n' "$saida" | awk -F': ' '/^Nos explorados/ {print $2}')
    pod=$(printf '%s\n' "$saida" | awk -F': ' '/^Nos podados/ {print $2}')
    tempo=$(printf '%s\n' "$saida" | awk -F': ' '/^Tempo \(ms\)/ {print $2}')

    if [ "$rc" -eq 124 ]; then
        status="TIMEOUT"
        valor="-"
        nos="-"
        pod="-"
        tempo=">300000"
        timeouts=$((timeouts + 1))
    elif [ "$rc" -ne 0 ]; then
        status="ERRO_EXEC"
        errors=$((errors + 1))
    elif [ "$valor" = "$gab" ]; then
        status="OK"
        ok=$((ok + 1))
    else
        status="ERRADO"
        wrong=$((wrong + 1))
    fi

    printf "%-30s %4s %8s %10s %-8s %14s %14s %12s\n" \
        "$name" "$n" "$valor" "$gab" "$status" "$nos" "$pod" "$tempo" | tee -a "$report"
done

printf '\nResumo: %s casos | %s corretos | %s errados | %s timeouts | %s erros de execucao\n' \
    "$total" "$ok" "$wrong" "$timeouts" "$errors" | tee -a "$report"
