#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include "graph.h"

#ifdef _WIN32
#include <windows.h>
double get_time_sec(void) {
    LARGE_INTEGER freq, counter;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)freq.QuadPart;
}
#else
double get_time_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}
#endif


void printDistanceMatrix(const char* title, int** distMatrix, int n) {
    
    printf("     ");
    for (int j = 0; j < n; j++) {
        printf("%3d ", j);
    }
    printf("\n");
    for (int j = 0; j < n; j++) {
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%3d  ", i);
        for (int j = 0; j < n; j++) {
            printf("%3d ", distMatrix[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    setlocale(LC_ALL, "Rus");
    srand((unsigned int)time(NULL));

    int n;
    double probability;

    printf("1) Введите количество вершин графа: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Некорректный ввод количества вершин.\n");
        return 1;
    }

    printf("2) Введите процент появления ребер: ");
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
            double r = (double)rand() / RAND_MAX * 100.0;
            if (r < probability) {
                matrix[i][j] = 1;
                matrix[j][i] = 1;
            } else {
                matrix[i][j] = 0;
                matrix[j][i] = 0;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = n - 1; j >= 0; j--) {
            if (matrix[i][j] == 1) {
                addEdge(adjListGraph, i, j);
            }
        }
    }

    printf("\nСгенерированная матрица смежности:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    printGraphAdjList(adjListGraph);

    int start_node;
    printf("\n3) Введите стартовую вершину (от 0 до %d): ", n - 1);
    if (scanf("%d", &start_node) != 1 || start_node < 0 || start_node >= n) {
        printf("Некорректный ввод стартовой вершины.\n");
        for (int i = 0; i < n; i++) free(matrix[i]);
        free(matrix);
        freeGraphAdjList(adjListGraph);
        return 1;
    }

    int* dist = (int*)malloc(n * sizeof(int));
    double t1, t2;

    t1 = get_time_sec();
    bfsMatrixDist(matrix, n, start_node, dist);
    t2 = get_time_sec();
    printf("1. BFS (Матрица смежности): Время = %.6f сек.\n", t2 - t1);
    printf("   Расстояния: ");
    for (int i = 0; i < n; i++) printf("[%d:%d] ", i, dist[i]);
    printf("\n\n");

    t1 = get_time_sec();
    bfsListDist(adjListGraph, start_node, dist);
    t2 = get_time_sec();
    printf("2. BFS (Списки смежности):  Время = %.6f сек.\n", t2 - t1);
    printf("   Расстояния: ");
    for (int i = 0; i < n; i++) printf("[%d:%d] ", i, dist[i]);
    printf("\n\n");

    t1 = get_time_sec();
    dfsMatrixDist(matrix, n, start_node, dist);
    t2 = get_time_sec();
    printf("3. DFS (Матрица смежности): Время = %.6f сек.\n", t2 - t1);
    printf("   Расстояния: ");
    for (int i = 0; i < n; i++) printf("[%d:%d] ", i, dist[i]);
    printf("\n\n");

    t1 = get_time_sec();
    dfsListDist(adjListGraph, start_node, dist);
    t2 = get_time_sec();
    printf("4. DFS (Списки смежности):  Время = %.6f сек.\n", t2 - t1);
    printf("   Расстояния: ");
    for (int i = 0; i < n; i++) printf("[%d:%d] ", i, dist[i]);
    printf("\n");

    int** distMatrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        distMatrix[i] = (int*)malloc(n * sizeof(int));
    }

    //printf("\nМатрица растояний для BFS:\n");
    for (int i = 0; i < n; i++) {
        bfsMatrixDist(matrix, n, i, distMatrix[i]);
    }
    printDistanceMatrix("Матрица расстояний — BFS (по матрице смежности)", distMatrix, n);
    printf("\n");


    //printf("\nМатрица растояний для DFS:\n");
    for (int i = 0; i < n; i++) {
        dfsMatrixDist(matrix, n, i, distMatrix[i]);
    }
    printDistanceMatrix("Матрица расстояний — DFS (по матрице смежности)", distMatrix, n);
       printf("\n");
    for (int i = 0; i < n; i++) {
        free(distMatrix[i]);
        free(matrix[i]);
    }
    free(distMatrix);
    free(matrix);
    free(dist);
    freeGraphAdjList(adjListGraph);

    return 0;
}