#include "../common/input.h"

#define MAXN 20
#define INF (1LL << 60)

static int negative_cycle(long long d[MAXN][MAXN],
                          int n)
{
    for (int i = 0; i < n; ++i)
        if (d[i][i] < 0)
            return 1;

    return 0;
}

int main(void)
{
    int n, m;
    long long d[MAXN][MAXN];

    if (!read_int(&n, 1, MAXN) ||
        !read_int(&m, 0, 400))
        return invalid_input();

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            d[i][j] = i == j ? 0 : INF;

    for (int e = 0; e < m; ++e) {
        int u, v, w;

        if (!read_int(&u, 0, n - 1) ||
            !read_int(&v, 0, n - 1) ||
            !read_int(&w, -1000000, 1000000))
            return invalid_input();

        if (w < d[u][v])
            d[u][v] = w;
    }

    if (negative_cycle(d, n)) {
        puts("NEGATIVE CYCLE");
        return 2;
    }

    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                if (d[i][k] == INF ||
                    d[k][j] == INF)
                    continue;

                long long candidate =
                    d[i][k] + d[k][j];

                if (candidate < d[i][j])
                    d[i][j] = candidate;
            }

        if (negative_cycle(d, n)) {
            puts("NEGATIVE CYCLE");
            return 2;
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (j > 0)
                putchar(' ');

            if (d[i][j] == INF)
                printf("INF");
            else
                printf("%lld", d[i][j]);
        }

        putchar('\n');
    }

    return 0;
}
