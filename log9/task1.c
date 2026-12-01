#include <stddef.h>
#include "graph.h"

void bfsMatrixDist(int** matrix, int n, int start, int* dist) {
    for (int i = 0; i < n; i++) dist[i] = -1;

    queue_push(start);
    dist[start] = 0;

    while (!queue_is_empty()) {
        int v = queue_pop();
        for (int i = 0; i < n; i++) {
            if (matrix[v][i] == 1 && dist[i] == -1) {
                queue_push(i);
                dist[i] = dist[v] + 1;
            }
        }
    }
}

void bfsListDist(GraphAdjList* graph, int start, int* dist) {
    int n = graph->numVertices;
    for (int i = 0; i < n; i++) dist[i] = -1;

    queue_push(start);
    dist[start] = 0;

    while (!queue_is_empty()) {
        int v = queue_pop();
        Node* temp = graph->adjLists[v];
        while (temp != NULL) {
            int adjVertex = temp->vertex;
            if (dist[adjVertex] == -1) {
                queue_push(adjVertex);
                dist[adjVertex] = dist[v] + 1;
            }
            temp = temp->next;
        }
    }
}
