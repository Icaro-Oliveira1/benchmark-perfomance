#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

long long obter_tempo_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000000000LL + ts.tv_nsec;
}

// Tarefa puramente computacional
void tarefa() {
    volatile long long soma = 0;
    for (int i = 1; i <= 100000; i++) {
        soma += i;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <numero_de_processos>\n", argv[0]);
        return 1;
    }

    int num_processos = atoi(argv[1]);
    pid_t pids[num_processos];
    
    // Medição do tempo de criação
    long long inicio_criacao = obter_tempo_ns();

    for (int i = 0; i < num_processos; i++) {
        pids[i] = fork();
        if (pids[i] < 0) {
            perror("fork");
            return 1;
        } else if (pids[i] == 0) {
            tarefa();
            exit(0);
        }
    }
    
    long long fim_criacao = obter_tempo_ns();

    // Espera todos os filhos terminarem para medir o tempo total
    for (int i = 0; i < num_processos; i++) {
        waitpid(pids[i], NULL, 0);
    }

    long long fim_total = obter_tempo_ns();

    // Calcula os tempos em milissegundos
    double tempo_criacao_ms = (fim_criacao - inicio_criacao) / 1000000.0;
    double tempo_total_ms = (fim_total - inicio_criacao) / 1000000.0;

    // Imprime os dois resultados separados por vírgula
    printf("%.3f,%.3f", tempo_criacao_ms, tempo_total_ms);

    return 0;
}