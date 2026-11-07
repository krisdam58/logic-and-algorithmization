#include <stddef.h>
#include "graph.h"

static void dfsMatrixRaw(int** matrix, int n, int v, int current_dist, int* dist) {
    if (dist[v] == -1 || current_dist < dist[v]) {
        dist[v] = current_dist;
        for (int i = 0; i < n; i++) {
            if (matrix[v][i] == 1) {
                dfsMatrixRaw(matrix, n, i, current_dist + 1, dist);
            }
        }
    }
}

void dfsMatrixDist(int** matrix, int n, int start, int* dist) {
    for (int i = 0; i < n; i++) dist[i] = -1;
    dfsMatrixRaw(matrix, n, start, 0, dist);
}

static void dfsListRaw(GraphAdjList* graph, int v, int current_dist, int* dist) {
    if (dist[v] == -1 || current_dist < dist[v]) {
        dist[v] = current_dist;
        Node* temp = graph->adjLists[v];
        while (temp != NULL) {
            dfsListRaw(graph, temp->vertex, current_dist + 1, dist);
            temp = temp->next;
        }
    }
}

void dfsListDist(GraphAdjList* graph, int start, int* dist) {
    int n = graph->numVertices;
    for (int i = 0; i < n; i++) dist[i] = -1;
    dfsListRaw(graph, start, 0, dist);
}
