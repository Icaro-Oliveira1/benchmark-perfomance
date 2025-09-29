#!/bin/bash

# Este script deve ser executado a partir do diretório raiz do projeto.

echo "=== BENCHMARK AUTOMATIZADO (C) ==="
echo "Compilando arquivos do diretório src/..."

# Compilação
gcc -O2 src/benchmark_processos.c -o benchmark_processos
gcc -O2 src/benchmark_threads.c -o benchmark_threads -lpthread

quantidades=(10 50 100 500 1000)
execucoes=3

# --- PROCESSOS ---
echo ""
echo "--- Benchmark com Processos (Média de 3 execuções) ---"
printf "%-10s | %-20s | %-20s\n" "Unidades" "Criação (ms)" "Execução Total (ms)"
printf "%-10s | %-20s | %-20s\n" "----------" "--------------------" "--------------------"

for qtd in "${quantidades[@]}"; do
    total_criacao=0; total_exec=0

    for i in $(seq 1 $execucoes); do
        tempos=$(./benchmark_processos $qtd)
        tempo_criacao=$(echo $tempos | cut -d',' -f1)
        tempo_exec=$(echo $tempos | cut -d',' -f2)

        total_criacao=$(echo "$total_criacao + $tempo_criacao" | bc)
        total_exec=$(echo "$total_exec + $tempo_exec" | bc)
    done

    media_criacao=$(echo "scale=3; $total_criacao / $execucoes" | bc -l)
    media_exec=$(echo "scale=3; $total_exec / $execucoes" | bc -l)

    printf "%-10s | %-20.3f | %-20.3f\n" "$qtd" "$media_criacao" "$media_exec"
done


# --- THREADS ---
echo ""
echo "--- Benchmark com Threads (Média de 3 execuções) ---"
printf "%-10s | %-20s | %-20s\n" "Unidades" "Criação (ms)" "Execução Total (ms)"
printf "%-10s | %-20s | %-20s\n" "----------" "--------------------" "--------------------"

for qtd in "${quantidades[@]}"; do
    total_criacao=0; total_exec=0

    for i in $(seq 1 $execucoes); do
        tempos=$(./benchmark_threads $qtd)
        tempo_criacao=$(echo $tempos | cut -d',' -f1)
        tempo_exec=$(echo $tempos | cut -d',' -f2)

        total_criacao=$(echo "$total_criacao + $tempo_criacao" | bc)
        total_exec=$(echo "$total_exec + $tempo_exec" | bc)
    done

    media_criacao=$(echo "scale=3; $total_criacao / $execucoes" | bc -l)
    media_exec=$(echo "scale=3; $total_exec / $execucoes" | bc -l)

    printf "%-10s | %-20.3f | %-20.3f\n" "$qtd" "$media_criacao" "$media_exec"
done

# Limpeza final
rm -f benchmark_processos benchmark_threads
echo ""
echo "Benchmark concluído."