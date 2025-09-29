============================================================
       Benchmark de Performance: Processos vs. Threads
============================================================

Essa é uma atividade desenvolvida para a disciplina de Linguagem de Programação 2, na qual ele é um estudo de performance comparativo entre a criação e execução de processos (via fork()) e threads (via pthread) em C, conforme especificado no exercício da disciplina de LPII.

----------------------------------------
Estrutura de Arquivos
----------------------------------------

O projeto está organizado na seguinte estrutura:

/
├── src/
│   ├── benchmark_processos.c   # Implementação com fork()
│   └── benchmark_threads.c     # Implementação com pthread()
├── benchmark.sh                # Script principal para automação
├── README.txt                  # Este arquivo de instruções
└── relatorio.txt               # Análise dos resultados obtidos

----------------------------------------
Pré-requisitos
----------------------------------------

Para executar o benchmark, você precisará de:
- Um compilador C (como o GCC).
- Um ambiente shell (como o Bash).
- A calculadora de linha de comando `bc` (geralmente já instalada em sistemas Linux).

----------------------------------------
Instruções de Execução
----------------------------------------

A execução é totalmente automatizada pelo script `benchmark.sh`.

1.  Abra o terminal na pasta raiz do projeto.

2.  Dê permissão de execução ao script (só precisa ser feito uma vez):
    ```sh
    chmod +x benchmark.sh
    ```

3.  Execute o script:
    ```sh
    ./benchmark.sh
    ```

O script irá realizar os seguintes passos automaticamente:
1.  Compilar os arquivos-fonte localizados no diretório `src/`.
2.  Executar cada um dos programas 3 vezes para as quantidades: 10, 50, 100, 500 e 1000.
3.  Calcular a média dos tempos de criação e do tempo total de execução.
4.  Exibir duas tabelas comparativas com os resultados no terminal.
5.  Remover os arquivos executáveis ao final da execução.