#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

long long obter_tempo_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000000000LL + ts.tv_nsec;
}

// Tarefa puramente computacional
void* tarefa(void* arg) {
    volatile long long soma = 0;
    for (int i = 1; i <= 100000; i++) {
        soma += i;
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <numero_de_threads>\n", argv[0]);
        return 1;
    }

    int num_threads = atoi(argv[1]);
    pthread_t threads[num_threads];

    // Medição do tempo de criação
    long long inicio_criacao = obter_tempo_ns();

    for (long i = 0; i < num_threads; i++) {
        if (pthread_create(&threads[i], NULL, tarefa, NULL) != 0) {
            perror("pthread_create");
            return 1;
        }
    }

    long long fim_criacao = obter_tempo_ns();

    // Espera todas as threads terminarem para o tempo total
    for (int i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            return 1;
        }
    }

    long long fim_total = obter_tempo_ns();
    
    // Calcula os tempos em milissegundos
    double tempo_criacao_ms = (fim_criacao - inicio_criacao) / 1000000.0;
    double tempo_total_ms = (fim_total - inicio_criacao) / 1000000.0;

    // Imprime os dois resultados separados por vírgula
    printf("%.3f,%.3f", tempo_criacao_ms, tempo_total_ms);

    return 0;
}