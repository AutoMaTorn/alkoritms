#include <stdio.h>
#include <stdlib.h>

#define INF 1000000000
#define N 10     // количество вершин (1..9)

// Структура ребра
typedef struct {
    int u, v, w;
} Edge;


// Список рёбер графа — ВАШ ВАРИАНТ
Edge edges[] = {
    {1, 8, 6},
    {1, 9, 20},
    {1, 7, 1},
    {2, 1, 2},
    {2, 8, 3},
    {2, 5, 4},
    {2, 3, 5},
    {3, 7, 2},
    {4, 9, 6},
    {4, 3, 5},
    {5, 7, 6},
    {5, 6, 9},
    {7, 8, 4},
    {8, 5, 4},
    {9, 7, 1}
};

int E = sizeof(edges) / sizeof(edges[0]);



// Алгоритм Дейкстры
void dijkstra(int start, int dist[], int parent[]) {
    int used[N] = {0};

    for (int i = 1; i < N; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[start] = 0;

    for (int k = 1; k <= 8; k++) {
        int v = -1;

        for (int i = 1; i < N; i++) {
            if (!used[i] && (v == -1 || dist[i] < dist[v]))
                v = i;
        }

        if (dist[v] == INF) break;
        used[v] = 1;

        for (int i = 0; i < E; i++) {
            if (edges[i].u == v) {
                int to = edges[i].v;
                int w = edges[i].w;
                if (dist[v] + w < dist[to]) {
                    dist[to] = dist[v] + w;
                    parent[to] = v;
                }
            }
        }
    }
}


// Восстановление пути
void printPath(int parent[], int target) {
    if (parent[target] == -1) {
        printf("%d", target);
        return;
    }
    printPath(parent, parent[target]);
    printf(" -> %d", target);
}


// Главная функция
int main() {
    int dist1[N], parent1[N];
    int dist2[N], parent2[N];

    int start = 2;
    int target = 7;

    printf("=== Алгоритм Дейкстры ===\n");
    dijkstra(start, dist1, parent1);
    
    // Вывод всех путей
    for (int i = 1; i < N; i++) {
        printf("%d -> %d : ", start, i);
        if (dist1[i] >= INF) {
            printf("нет пути\n");
        } else {
            printf("длина = %d, путь = ", dist1[i]);
            printPath(parent1, i);
            printf("\n");
        }
    }

    // Выделенный вывод кратчайшего пути из 2 в 7
    printf("\n=== Кратчайший путь из %d в %d ===\n", start, target);
    if (dist1[target] >= INF) {
        printf("Пути не существует\n");
    } else {
        printf("Длина пути: %d\n", dist1[target]);
        printf("Путь: ");
        printPath(parent1, target);
        printf("\n");
    }

    return 0;
}
