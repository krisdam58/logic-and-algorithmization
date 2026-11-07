#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "graph.h"
#include <locale.h>

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    int n;
    double probability;

    printf("Введите количество вершин графа: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Некорректный ввод количества вершин.\n");
        return 1;
    }

    printf("Введите процент появления ребер (0-100): ");
    if (scanf("%lf", &probability) != 1 || probability < 0 || probability > 100) {
        printf("Некорректный ввод вероятности.\n");
        return 1;
    }

    int** matrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        matrix[i] = (int*)malloc(n * sizeof(int));
    }

    GraphAdjList* adjListGraph = createGraphAdjList(n);

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            double r = (double)rand() / RAND_MAX * 100;
            if (r < probability) {
                matrix[i][j] = 1;
                matrix[j][i] = 1; 
            }
            else {
                matrix[i][j] = 0;
                matrix[j][i] = 0;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 1) {
                addEdge(adjListGraph, i, j);
            }
        }
    }

    if (n <= 15) {
        printf("\nСгенерированная матрица смежности:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) printf("%d ", matrix[i][j]);
            printf("\n");
        }
    }
    else {
        printf("\nГраф слишком большой (N = %d), вывод матрицы пропущен.\n", n);
    }

    int start_node = 0;
    int* dist = (int*)malloc(n * sizeof(int));
    clock_t start_t, end_t;

    printf("\nЗАМЕРЫ ВРЕМЕНИ И РАБОТЫ АЛГОРИТМОВ\n", start_node);

    start_t = clock();
    bfsMatrixDist(matrix, n, start_node, dist);
    end_t = clock();
    printf("1. BFS (Матрица смежности): Время = %.6f сек.\n", (double)(end_t - start_t) / CLOCKS_PER_SEC);

    start_t = clock();
    bfsListDist(adjListGraph, start_node, dist);
    end_t = clock();
    printf("2. BFS (Списки смежности):  Время = %.6f сек.\n", (double)(end_t - start_t) / CLOCKS_PER_SEC);
    if (n <= 20) {
        printf("   Расстояния (BFS): ");
        for (int i = 0; i < n; i++) printf("[%d:%d] ", i, dist[i]);
        printf("\n");
    }

    start_t = clock();
    dfsMatrixDist(matrix, n, start_node, dist);
    end_t = clock();
    printf("3. DFS (Матрица смежности): Время = %.6f сек.\n", (double)(end_t - start_t) / CLOCKS_PER_SEC);

    start_t = clock();
    dfsListDist(adjListGraph, start_node, dist);
    end_t = clock();
    printf("4. DFS (Списки смежности):  Время = %.6f сек.\n", (double)(end_t - start_t) / CLOCKS_PER_SEC);
    if (n <= 20) {
        printf("   Расстояния (DFS): ");
        for (int i = 0; i < n; i++) printf("[%d:%d] ", i, dist[i]);
        printf("\n");
    }

    free(dist);
    for (int i = 0; i < n; i++) free(matrix[i]);
    free(matrix);
    freeGraphAdjList(adjListGraph);

    return 0;
}
