#include "../common/input.h"

#define MAXN 20

typedef struct {
    int n;
    int edge[MAXN][MAXN];
    int color[MAXN];
    int parent[MAXN];
    int start;
    int end;
} Graph;

static void shift_graph(Graph *g, int shift)
{
    int temp[MAXN][MAXN] = {0};

    shift %= g->n;

    for (int i = 0; i < g->n; ++i)
        for (int j = 0; j < g->n; ++j)
            temp[(i + shift) % g->n]
                [(j + shift) % g->n] = g->edge[i][j];

    for (int i = 0; i < g->n; ++i)
        for (int j = 0; j < g->n; ++j)
            g->edge[i][j] = temp[i][j];
}

static int dfs(Graph *g, int u)
{
    g->color[u] = 1;

    for (int v = 0; v < g->n; ++v) {
        if (!g->edge[u][v])
            continue;

        if (g->color[v] == 1) {
            g->start = v;
            g->end = u;
            return 1;
        }

        if (g->color[v] == 0) {
            g->parent[v] = u;

            if (dfs(g, v))
                return 1;
        }
    }

    g->color[u] = 2;
    return 0;
}

static int find_cycle(Graph *g)
{
    for (int i = 0; i < g->n; ++i) {
        g->color[i] = 0;
        g->parent[i] = -1;
    }

    for (int i = 0; i < g->n; ++i)
        if (g->color[i] == 0 && dfs(g, i))
            return 1;

    return 0;
}

static int print_cycle(const Graph *g)
{
    int path[MAXN];
    int size = 0;
    int current = g->end;

    while (1) {
        if (current < 0 ||
            current >= g->n ||
            size >= MAXN)
            return 0;

        path[size++] = current;

        if (current == g->start)
            break;

        current = g->parent[current];
    }

    printf("DEADLOCK\nCYCLE: ");

    for (int i = size - 1; i >= 0; --i)
        printf("%d -> ", path[i]);

    printf("%d\n", g->start);
    return 1;
}

int main(void)
{
    Graph g = {0};
    int shift;

    if (!read_int(&g.n, 1, MAXN))
        return invalid_input();

    for (int i = 0; i < g.n; ++i)
        for (int j = 0; j < g.n; ++j)
            if (!read_int(&g.edge[i][j], 0, 1))
                return invalid_input();

    if (!read_int(&shift, 0, 1000000))
        return invalid_input();

    shift_graph(&g, shift);

    if (find_cycle(&g)) {
        if (!print_cycle(&g))
            return 1;
    } else {
        puts("NO DEADLOCK");
    }

    return 0;
}
