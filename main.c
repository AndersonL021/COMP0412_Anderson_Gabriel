#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "sorting.h"

// Tipos de vetores para teste
typedef enum {
    RANDOM,
    ASCENDING,
    DESCENDING
} ArrayType;

// Função para gerar vetores de diferentes tipos
void generate_array(int *A, int n, ArrayType type) {
    switch (type) {
        case RANDOM:
            for (int i = 0; i < n; i++) {
                A[i] = rand() % 10000;
            }
            break;
        
        case ASCENDING:
            for (int i = 0; i < n; i++) {
                A[i] = i;
            }
            break;
        
        case DESCENDING:
            for (int i = 0; i < n; i++) {
                A[i] = n - i - 1;
            }
            break;
    }
}

// Função para copiar array
void copy_array(int *dest, int *src, int n) {
    memcpy(dest, src, n * sizeof(int));
}

// Função para verificar se o array está ordenado
int is_sorted(int *A, int n) {
    for (int i = 0; i < n - 1; i++) {
        if (A[i] > A[i + 1]) {
            return 0;
        }
    }
    return 1;
}

// Função para imprimir array (útil para debug)
void print_array(int *A, int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", A[i]);
        if (i < n - 1) printf(", ");
    }
    printf("]\n");
}

// Função para medir tempo de execução
double measure_time(void (*sort_func)(int*, int), int *A, int n) {
    clock_t start, end;
    
    start = clock();
    sort_func(A, n);
    end = clock();
    
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

// Função para obter nome do tipo de array
const char* get_array_type_name(ArrayType type) {
    switch (type) {
        case RANDOM: return "Aleatório";
        case ASCENDING: return "Crescente";
        case DESCENDING: return "Decrescente";
        default: return "Desconhecido";
    }
}

// Função para obter nome do algoritmo
const char* get_algorithm_name(int algo) {
    switch (algo) {
        case 0: return "Insertion Sort";
        case 1: return "Merge Sort";
        case 2: return "Quick Sort";
        default: return "Desconhecido";
    }
}

// Função principal de teste que gera resultados em Markdown
void run_tests_and_generate_markdown() {
    // Tamanhos de vetores para teste
    int sizes[] = {100, 500, 1000, 5000, 10000, 50000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    // Tipos de vetores
    ArrayType types[] = {RANDOM, ASCENDING, DESCENDING};
    int num_types = sizeof(types) / sizeof(types[0]);

    // Algoritmos de ordenação
    void (*algorithms[])(int*, int) = {insertion, mergesort2, quicksort};
    int num_algorithms = sizeof(algorithms) / sizeof(algorithms[0]);

    // Abre arquivo Markdown para escrita
    FILE *md = fopen("resultados.md", "w");
    if (md == NULL) {
        printf("Erro ao criar arquivo resultados.md\n");
        return;
    }

    // Escreve cabeçalho do Markdown
    time_t now = time(NULL);
    fprintf(md, "# Análise de Desempenho dos Algoritmos de Ordenação\n\n");
    fprintf(md, "## Informações do Teste\n\n");
    fprintf(md, "- **Data de execução:** %s", ctime(&now));
    fprintf(md, "- **Algoritmos testados:** Insertion Sort, Merge Sort, Quick Sort\n");
    fprintf(md, "- **Tipos de vetores:** Aleatório, Crescente, Decrescente\n");
    fprintf(md, "- **Tamanhos testados:** ");
    for (int i = 0; i < num_sizes; i++) {
        fprintf(md, "%d", sizes[i]);
        if (i < num_sizes - 1) fprintf(md, ", ");
    }
    fprintf(md, "\n\n");

    fprintf(md, "## Resultados Completos\n\n");
    fprintf(md, "| Algoritmo | Tipo | Tamanho | Tempo (s) | Status |\n");
    fprintf(md, "|-----------|------|---------|-----------|--------|\n");

    printf("=================================================================\n");
    printf("EXECUTANDO TESTES E GERANDO RESULTADOS\n");
    printf("=================================================================\n\n");

    // Para cada algoritmo
    for (int algo = 0; algo < num_algorithms; algo++) {
        // Para cada tipo de vetor
        for (int type_idx = 0; type_idx < num_types; type_idx++) {
            ArrayType type = types[type_idx];

            // Para cada tamanho
            for (int size_idx = 0; size_idx < num_sizes; size_idx++) {
                int n = sizes[size_idx];

                printf("Testando %s com vetor %s de tamanho %d...\n",
                       get_algorithm_name(algo),
                       get_array_type_name(type),
                       n);

                // Pula insertion sort para tamanhos muito grandes
                if (algo == 0 && n > 10000) {
                    fprintf(md, "| %s | %s | %d | --- | SKIP |\n",
                            get_algorithm_name(algo),
                            get_array_type_name(type),
                            n);
                    continue;
                }

                // Aloca e gera array
                int *original = (int *)malloc(n * sizeof(int));
                int *test = (int *)malloc(n * sizeof(int));

                generate_array(original, n, type);
                copy_array(test, original, n);

                // Mede tempo
                double time = measure_time(algorithms[algo], test, n);

                // Verifica se está ordenado
                int sorted = is_sorted(test, n);

                // Escreve no Markdown
                fprintf(md, "| %s | %s | %d | %.6f | %s |\n",
                        get_algorithm_name(algo),
                        get_array_type_name(type),
                        n,
                        time,
                        sorted ? "✓" : "✗");

                free(original);
                free(test);
            }
        }
    }

    // Adiciona análise por algoritmo
    fprintf(md, "\n## Análise por Algoritmo\n\n");

    fprintf(md, "### Insertion Sort\n\n");
    fprintf(md, "- **Complexidade:** O(n²) no pior caso\n");
    fprintf(md, "- **Melhor para:** Vetores pequenos ou quase ordenados\n");
    fprintf(md, "- **Observações:** Desempenho degradado significativamente com vetores grandes\n\n");

    fprintf(md, "### Merge Sort\n\n");
    fprintf(md, "- **Complexidade:** O(n log n) em todos os casos\n");
    fprintf(md, "- **Melhor para:** Vetores grandes, quando estabilidade é importante\n");
    fprintf(md, "- **Observações:** Desempenho consistente independente da ordem inicial\n\n");

    fprintf(md, "### Quick Sort\n\n");
    fprintf(md, "- **Complexidade:** O(n log n) no caso médio, O(n²) no pior caso\n");
    fprintf(md, "- **Melhor para:** Vetores grandes com dados aleatórios\n");
    fprintf(md, "- **Observações:** Geralmente o mais rápido na prática para dados aleatórios\n\n");

    fprintf(md, "## Conclusões\n\n");
    fprintf(md, "1. Para vetores pequenos (n < 1000), o Insertion Sort pode ser competitivo\n");
    fprintf(md, "2. Para vetores grandes, Merge Sort e Quick Sort são significativamente mais rápidos\n");
    fprintf(md, "3. Quick Sort tende a ser o mais rápido para dados aleatórios\n");
    fprintf(md, "4. Merge Sort tem desempenho mais previsível em todos os casos\n");
    fprintf(md, "5. A ordem inicial dos dados afeta significativamente o desempenho do Insertion Sort\n");

    fflush(md);
    fclose(md);

    printf("\n=================================================================\n");
    printf("TESTE CONCLUÍDO - Resultados salvos em 'resultados.md'\n");
    printf("=================================================================\n");
}

int main() {
    // Inicializa gerador de números aleatórios
    srand(time(NULL));

    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║     PROJETO DE ANÁLISE DE ALGORITMOS DE ORDENAÇÃO            ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n");
    printf("\n");

    // Executa testes e gera arquivo Markdown
    run_tests_and_generate_markdown();

    printf("\nAbra o arquivo 'resultados.md' para ver os resultados completos.\n\n");

    return 0;
}

