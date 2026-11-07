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

typedef struct Queue {
    int* items;
    int front;
    int rear;
    int capacity;
} Queue;

Queue* createQueue(int capacity);
bool isEmpty(Queue* q);
void push(Queue* q, int value);
int pop(Queue* q);
void freeQueue(Queue* q);

GraphAdjList* createGraphAdjList(int vertices);
void addEdge(GraphAdjList* graph, int src, int dest);
void freeGraphAdjList(GraphAdjList* graph);

void bfsMatrixDist(int** matrix, int n, int start, int* dist);
void bfsListDist(GraphAdjList* graph, int start, int* dist);

void dfsMatrixDist(int** matrix, int n, int start, int* dist);
void dfsListDist(GraphAdjList* graph, int start, int* dist);

#endif
