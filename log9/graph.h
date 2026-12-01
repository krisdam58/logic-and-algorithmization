#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct GraphAdjList {
    int numVertices;
    Node** adjLists;
} GraphAdjList;

void queue_push(int value);
int queue_pop(void);
bool queue_is_empty(void);

GraphAdjList* createGraphAdjList(int vertices);
void addEdge(GraphAdjList* graph, int src, int dest);
void printGraphAdjList(GraphAdjList* graph);
void freeGraphAdjList(GraphAdjList* graph);

void bfsMatrixDist(int** matrix, int n, int start, int* dist);
void bfsListDist(GraphAdjList* graph, int start, int* dist);

void dfsMatrixDist(int** matrix, int n, int start, int* dist);
void dfsListDist(GraphAdjList* graph, int start, int* dist);

#endif
