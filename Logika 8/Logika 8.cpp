#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <locale.h>

typedef struct {
    int n;
    int** mat;
} Graph;
typedef struct Node {
    int value;
    struct Node* next;
} Node;
typedef struct {
    Node* head;
    Node* last;
} LinkedQueue;
typedef struct {
    int* data;
    int count;
} Neighbors;

static void queue_init(LinkedQueue* q) { q->head = NULL; q->last = NULL; }
static void queue_push(LinkedQueue* q, int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    node->next = NULL;
    if (q->last == NULL) { q->head = node; q->last = node; return; }
    q->last->next = node;
    q->last = node;
}

static int queue_pop(LinkedQueue* q, int* value) {
    if (q->head == NULL) return 0;
    *value = q->head->value;
    Node* tmp = q->head;
    q->head = q->head->next;
    if (q->head == NULL) q->last = NULL;
    free(tmp);
    return 1;
}

static int queue_is_empty(LinkedQueue* q) { return q->head == NULL; }

static Graph graph_create(int n, double p) {
    Graph g;
    g.n = n;
    g.mat = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) g.mat[i] = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((double)rand() / RAND_MAX * 100.0 < p) {
                g.mat[i][j] = 1;
                g.mat[j][i] = 1;
            }
        }
    }
    //for (int i = 0; i < n; i++) {
    //    if ((double)rand() / RAND_MAX * 100.0 < p) g.mat[i][i] = 1;
    //}
    return g;
}

static void graph_free(Graph* g) {
    if (g->mat) {
        for (int i = 0; i < g->n; i++) free(g->mat[i]);
        free(g->mat);
        g->mat = NULL;
    }
    g->n = 0;
}

static void graph_print_matrix(Graph* g) {
    if (g->n == 0) { printf("Граф ещё не создан.\n"); return; }
    printf("\nМатрица смежности:\n");
    printf("    ");
    for (int j = 0; j < g->n; j++) printf("%3d", j + 1);
    printf("\n");
    for (int i = 0; i < g->n; i++) {
        printf("%3d ", i + 1);
        for (int j = 0; j < g->n; j++) printf("%3d", g->mat[i][j]);
        printf("\n");
    }
}

static Neighbors* graph_adjacency_list(Graph* g) {
    Neighbors* list = (Neighbors*)malloc(g->n * sizeof(Neighbors));
    for (int i = 0; i < g->n; i++) {
        list[i].data = (int*)malloc(g->n * sizeof(int));
        list[i].count = 0;
        for (int j = 0; j < g->n; j++) {
            if (g->mat[i][j] == 1) list[i].data[list[i].count++] = j;
        }
    }
    return list;
}

static void adj_list_free(Neighbors* list, int n) {
    for (int i = 0; i < n; i++) free(list[i].data);
    free(list);
}

static void graph_print_adjacency_list(Graph* g) {
    if (g->n == 0) { printf("Граф ещё не создан.\n"); return; }
    printf("\nСписки смежности:\n");
    Neighbors* list = graph_adjacency_list(g);
    for (int i = 0; i < g->n; i++) {
        printf("%d: ", i + 1);
        if (list[i].count == 0) { printf("нет смежных вершин\n"); continue; }
        for (int k = 0; k < list[i].count; k++) {
            if (k > 0) printf(", ");
            printf("%d", list[i].data[k] + 1);
        }
        printf("\n");
    }
    adj_list_free(list, g->n);
}
//BFS
static int next_start_vertex(int sv, int start) {
    if (sv == 0) return start;
    int v = sv - 1;
    if (v >= start) v++;
    return v;
}

static int* bfs_matrix(Graph* g, int start, int* order_len) {
    int* order = (int*)malloc(g->n * sizeof(int));
    int* queue = (int*)malloc(g->n * sizeof(int));
    char* visited = (char*)calloc(g->n, 1);
    *order_len = 0;

    for (int sv = 0; sv < g->n; sv++) {
        int v = next_start_vertex(sv, start);
        if (visited[v]) continue;

        int qh = 0, qt = 0;
        queue[qt++] = v;
        visited[v] = 1;

        while (qh < qt) {
            int cur = queue[qh++];
            order[(*order_len)++] = cur;
            for (int to = 0; to < g->n; to++) {
                if (g->mat[cur][to] == 1 && !visited[to]) {
                    queue[qt++] = to;
                    visited[to] = 1;
                }
            }
        }
    }

    free(queue);
    free(visited);
    return order;
}

static int* bfs_linked_queue(Graph* g, int start, int* order_len) {
    int* order = (int*)malloc(g->n * sizeof(int));
    char* visited = (char*)calloc(g->n, 1);
    *order_len = 0;

    for (int sv = 0; sv < g->n; sv++) {
        int v = next_start_vertex(sv, start);
        if (visited[v]) continue;

        LinkedQueue q;
        queue_init(&q);
        queue_push(&q, v);
        visited[v] = 1;

        int cur;
        while (queue_pop(&q, &cur)) {
            order[(*order_len)++] = cur;
            for (int to = 0; to < g->n; to++) {
                if (g->mat[cur][to] == 1 && !visited[to]) {
                    queue_push(&q, to);
                    visited[to] = 1;
                }
            }
        }
    }

    free(visited);
    return order;
}

static int* bfs_adjacency_list(Graph* g, int start, int* order_len) {
    Neighbors* list = graph_adjacency_list(g);
    int* order = (int*)malloc(g->n * sizeof(int));
    int* queue = (int*)malloc(g->n * sizeof(int));
    char* visited = (char*)calloc(g->n, 1);
    *order_len = 0;

    for (int sv = 0; sv < g->n; sv++) {
        int v = next_start_vertex(sv, start);
        if (visited[v]) continue;

        int qh = 0, qt = 0;
        queue[qt++] = v;
        visited[v] = 1;

        while (qh < qt) {
            int cur = queue[qh++];
            order[(*order_len)++] = cur;
            for (int k = 0; k < list[cur].count; k++) {
                int to = list[cur].data[k];
                if (!visited[to]) {
                    queue[qt++] = to;
                    visited[to] = 1;
                }
            }
        }
    }

    free(queue);
    free(visited);
    adj_list_free(list, g->n);
    return order;
}

static int* bfs_adjacency_list_q(Graph* g, int start, int* order_len) {
    Neighbors* list = graph_adjacency_list(g);
    int* order = (int*)malloc(g->n * sizeof(int));
    char* visited = (char*)calloc(g->n, 1);
    *order_len = 0;

    for (int sv = 0; sv < g->n; sv++) {
        int v = next_start_vertex(sv, start);
        if (visited[v]) continue;

        LinkedQueue q;
        queue_init(&q);
        queue_push(&q, v);
        visited[v] = 1;

        int cur;
        while (queue_pop(&q, &cur)) {
            order[(*order_len)++] = cur;
            for (int k = 0; k < list[cur].count; k++) {
                int to = list[cur].data[k];
                if (!visited[to]) {
                    queue_push(&q, to);
                    visited[to] = 1;
                }
            }
        }
    }

    free(visited);
    adj_list_free(list, g->n);
    return order;
}

//Вспомогательный вывод

static void print_order(const char* title, int* order, int len) {
    printf("\n%s\n", title);
    printf("Порядок посещения вершин: ");
    for (int i = 0; i < len; i++) {
        if (i > 0) printf(" -> ");
        printf("%d", order[i] + 1);
    }
    printf("\n");
}

//Замер времени

static double get_time_seconds(void) {
    LARGE_INTEGER freq, counter;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)freq.QuadPart;
}

static void print_duration(const char* prefix, double sec) {
    if (sec < 1e-6) printf("%s%.3f нс\n", prefix, sec * 1e9);
    else if (sec < 1e-3) printf("%s%.3f мкс\n", prefix, sec * 1e6);
    else if (sec < 1.0) printf("%s%.3f мс\n", prefix, sec * 1e3);
    else                 printf("%s%.3f с\n", prefix, sec);
}

//Сравнение времени

static void compare_time(Graph* g, int start) {
    printf("\nСравнение времени выполнения BFS:\n");

    int len1, len2, len3, len4;
    double t0, t1;

    t0 = get_time_seconds();
    int* order1 = bfs_matrix(g, start, &len1);
    t1 = get_time_seconds();
    double time1 = t1 - t0;

    t0 = get_time_seconds();
    int* order2 = bfs_linked_queue(g, start, &len2);
    t1 = get_time_seconds();
    double time2 = t1 - t0;

    t0 = get_time_seconds();
    int* order3 = bfs_adjacency_list(g, start, &len3);
    t1 = get_time_seconds();
    double time3 = t1 - t0;

    t0 = get_time_seconds();
    int* order4 = bfs_adjacency_list_q(g, start, &len4);
    t1 = get_time_seconds();
    double time4 = t1 - t0;

    print_duration("\nВремя BFS по матрице смежности (queue): ", time1);
    print_duration("Время BFS по матрице смежности (очередь): ", time2);
    print_duration("Время BFS по спискам смежности: ", time3);
    print_duration("Время BFS по спискам смежности: ", time4);

    free(order1);
    free(order2);
    free(order3);
    free(order4);
}

//Ввод

static int read_int(const char* prompt, int min, int max) {
    int v;
    while (1) {
        printf("%s", prompt);
        if (scanf_s("%d", &v) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Ошибка: Ошибка ввода\n");
            continue;
        }
        if (v < min || v > max) {
            printf("Ошибка: Ошибка диапазона\n");
            continue;
        }
        return v;
    }
}

static double read_probability(void) {
    double p;
    while (1) {
        printf("Вероятность появления ребра (0-100%%): ");
        if (scanf_s("%lf", &p) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Ошибка ввода вероятности\n");
            continue;
        }
        if (p >= 0 && p <= 100) return p;
        printf("Ошибка диапазона вероятности\n");
    }
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    Graph  g = { 0, NULL };
    double probability = 30.0;

    while (1) {
        printf("\n         Меню\n");
        printf("Обход графа в ширину (BFS)\n");
        printf("1. Создать случайный граф\n");
        printf("2. Вывести матрицу смежности\n");
        printf("3. BFS по матрице смежности (queue)\n");
        printf("4. BFS по матрице (очередь)\n");
        printf("5. Сравнить время 4-x реализаций BFS\n");
        printf("6. Вывести списки смежности\n");
        printf("7. BFS по спискам смежности\n");
        printf("8. Указать вероятность появления ребра\n");
        printf("9. BFS по спискам смежности (очередь)\n");
        printf("0. Выход\n");

        int choice = read_int("Выберите пункт меню: ", 0, 9);

        if (choice == 0) {
            printf("Работа программы завершена.\n");
            graph_free(&g);
            return 0;
        }

        switch (choice) {
        case 1: {
            int n = read_int("Количество вершин: ", 1, 100000);
            graph_free(&g);
            g = graph_create(n, probability);
            printf("Граф создан: вершин — %d, вероятность каждого ребра — %.2f%%.\n",
                n, probability);
            graph_print_matrix(&g);
            break;
        }

        case 2:
            graph_print_matrix(&g);
            break;

        case 3: {
            if (g.n == 0) { printf("Сначала создайте граф.\n"); break; }
            int start = read_int("Введите начальную вершину: ", 1, g.n) - 1;

            int order_len;
            double t0 = get_time_seconds();
            int* order = bfs_matrix(&g, start, &order_len);
            double elapsed = get_time_seconds() - t0;

            print_order("Обход в ширину по матрице смежности:", order, order_len);
            print_duration("Время выполнения: ", elapsed);
            free(order);
            break;
        }

        case 4: {
            if (g.n == 0) { printf("Сначала создайте граф.\n"); break; }
            int start = read_int("Введите начальную вершину: ", 1, g.n) - 1;

            int order_len;
            double t0 = get_time_seconds();
            int* order = bfs_linked_queue(&g, start, &order_len);
            double elapsed = get_time_seconds() - t0;

            print_order("Обход в ширину с самостоятельно реализованной очередью:",
                order, order_len);
            print_duration("Время выполнения: ", elapsed);
            free(order);
            break;
        }

        case 5: {
            if (g.n == 0) { printf("Сначала создайте граф.\n"); break; }
            int start = read_int("Введите начальную вершину: ", 1, g.n) - 1;
            compare_time(&g, start);
            break;
        }

        case 6:
            graph_print_adjacency_list(&g);
            break;

        case 7: {
            if (g.n == 0) { printf("Сначала создайте граф.\n"); break; }
            int start = read_int("Введите начальную вершину: ", 1, g.n) - 1;

            int order_len;
            double t0 = get_time_seconds();
            int* order = bfs_adjacency_list(&g, start, &order_len);
            double elapsed = get_time_seconds() - t0;

            print_order("Обход в ширину по спискам смежности:", order, order_len);
            print_duration("Время выполнения: ", elapsed);
            free(order);
            break;
        }

        case 8:
            probability = read_probability();
            printf("Установлена вероятность %.2f%%. "
                "Она будет использована при следующей генерации графа.\n",
                probability);
            break;

        case 9: {
            if (g.n == 0) { printf("Сначала создайте граф.\n"); break; }
            int start = read_int("Введите начальную вершину: ", 1, g.n) - 1;

            int order_len;
            double t0 = get_time_seconds();
            int* order = bfs_adjacency_list_q(&g, start, &order_len);
            double elapsed = get_time_seconds() - t0;

            print_order("Обход в ширину по спискам смежности:", order, order_len);
            print_duration("Время выполнения: ", elapsed);
            free(order);
            break;
        }
        }
    }
    return 0;
}