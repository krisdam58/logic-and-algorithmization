#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

struct node {
    int inf;
    struct node* next;
};

static struct node* head = NULL;
static struct node* last = NULL;

static struct node* get_struct(int value) {
    struct node* p = NULL;
    if ((p = (struct node*)malloc(sizeof(struct node))) == NULL) {
        printf("Ошибка при распределении памяти\n");
        exit(1);
    }
    p->inf = value;
    p->next = NULL;
    return p;
}

void queue_push(int value) {
    struct node* p = get_struct(value);
    if (head == NULL && p != NULL) {
        head = p;
        last = p;
    }
    else if (head != NULL && p != NULL) {
        last->next = p;
        last = p;
    }
}

int queue_pop(void) {
    if (head == NULL) {
        return -1;
    }
    struct node* temp = head;
    int val = temp->inf;
    head = head->next;
    if (head == NULL) {
        last = NULL;
    }
    free(temp);
    return val;
}

bool queue_is_empty(void) {
    return head == NULL;
}

GraphAdjList* createGraphAdjList(int vertices) {
    GraphAdjList* graph = (GraphAdjList*)malloc(sizeof(GraphAdjList));
    graph->numVertices = vertices;
    graph->adjLists = (Node**)malloc(vertices * sizeof(Node*));
    for (int i = 0; i < vertices; i++) {
        graph->adjLists[i] = NULL;
    }
    return graph;
}

void addEdge(GraphAdjList* graph, int src, int dest) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = dest;
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;
}

void printGraphAdjList(GraphAdjList* graph) {
    printf("\nСписки смежности графа:\n");
    for (int i = 0; i < graph->numVertices; i++) {
        Node* temp = graph->adjLists[i];
        printf("Вершина %d: ", i);
        if (temp == NULL) {
            printf("нет смежных");
        }
        while (temp != NULL) {
            printf("%d", temp->vertex);
            if (temp->next != NULL) {
                printf(" -> ");
            }
            temp = temp->next;
        }
        printf("\n");
    }
}

void freeGraphAdjList(GraphAdjList* graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        Node* temp = graph->adjLists[i];
        while (temp) {
            Node* toDelete = temp;
            temp = temp->next;
            free(toDelete);
        }
    }
    free(graph->adjLists);
    free(graph);
}
