#include "../common/input.h"

#define MAXN 20
#define INF 1000000000LL

typedef struct Edge {
    int to;
    int weight;
    struct Edge *next;
} Edge;

typedef struct {
    int n;
    Edge *adj[MAXN];
} Graph;

static void free_graph(Graph *g)
{
    for (int i = 0; i < g->n; ++i) {
        Edge *e = g->adj[i];

        while (e) {
            Edge *next = e->next;
            free(e);
            e = next;
        }

        g->adj[i] = NULL;
    }
}

static int add_edge(Graph *g, int u,
                    int v, int w)
{
    Edge *a = malloc(sizeof *a);
    Edge *b = malloc(sizeof *b);

    if (!a || !b) {
        free(a);
        free(b);
        return 0;
    }

    *a = (Edge){v, w, g->adj[u]};
    g->adj[u] = a;

    *b = (Edge){u, w, g->adj[v]};
    g->adj[v] = b;

    return 1;
}

static void dijkstra(const Graph *g, int start,
                     long long *dist, int *parent)
{
    int visited[MAXN] = {0};

    for (int i = 0; i < g->n; ++i) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[start] = 0;

    for (int i = 0; i < g->n; ++i) {
        int u = -1;

        for (int v = 0; v < g->n; ++v)
            if (!visited[v] &&
                dist[v] < INF &&
                (u == -1 || dist[v] < dist[u]))
                u = v;

        if (u == -1)
            break;

        visited[u] = 1;

        for (const Edge *e = g->adj[u];
             e; e = e->next) {
            int v = e->to;
            long long next = dist[u] + e->weight;

            if (!visited[v] && next < dist[v]) {
                dist[v] = next;
                parent[v] = u;
            }
        }
    }
}

int main(void)
{
    Graph g = {0};
    int m, start, target;

    if (!read_int(&g.n, 1, MAXN) ||
        !read_int(&m, 0, 400) ||
        !read_int(&start, 0, g.n - 1) ||
        !read_int(&target, 0, g.n - 1))
        return invalid_input();

    for (int i = 0; i < m; ++i) {
        int u, v, w;

        if (!read_int(&u, 0, g.n - 1) ||
            !read_int(&v, 0, g.n - 1) ||
            !read_int(&w, 0, 1000000)) {
            free_graph(&g);
            return invalid_input();
        }

        if (!add_edge(&g, u, v, w)) {
            free_graph(&g);
            fprintf(stderr, "Allocation failed.\n");
            return 1;
        }
    }

    long long dist[MAXN];
    int parent[MAXN];

    dijkstra(&g, start, dist, parent);

    if (dist[target] == INF) {
        puts("UNREACHABLE");
        free_graph(&g);
        return 0;
    }

    int path[MAXN];
    int length = 0;
    int v = target;

    while (v >= 0 && length < MAXN) {
        path[length++] = v;

        if (v == start)
            break;

        v = parent[v];
    }

    if (path[length - 1] != start) {
        free_graph(&g);
        return 1;
    }

    printf("DISTANCE: %lld\n", dist[target]);
    printf("PATH:");

    for (int i = length - 1; i >= 0; --i)
        printf(" %d", path[i]);

    putchar('\n');

    free_graph(&g);

    return 0;
}
