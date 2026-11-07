#include <stddef.h>
#include "graph.h"

void bfsMatrixDist(int** matrix, int n, int start, int* dist) {
    for (int i = 0; i < n; i++) dist[i] = -1;

    Queue* q = createQueue(n);
    push(q, start);
    dist[start] = 0;

    while (!isEmpty(q)) {
        int v = pop(q);
        for (int i = 0; i < n; i++) {
            if (matrix[v][i] == 1 && dist[i] == -1) {
                push(q, i);
                dist[i] = dist[v] + 1;
            }
        }
    }
    freeQueue(q);
}

void bfsListDist(GraphAdjList* graph, int start, int* dist) {
    int n = graph->numVertices;
    for (int i = 0; i < n; i++) dist[i] = -1;

    Queue* q = createQueue(n);
    push(q, start);
    dist[start] = 0;

    while (!isEmpty(q)) {
        int v = pop(q);
        Node* temp = graph->adjLists[v];
        while (temp != NULL) {
            int adjVertex = temp->vertex;
            if (dist[adjVertex] == -1) {
                push(q, adjVertex);
                dist[adjVertex] = dist[v] + 1;
            }
            temp = temp->next;
        }
    }
    freeQueue(q);
}
