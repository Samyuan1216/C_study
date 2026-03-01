#include <stdio.h>
#include <stdlib.h>

void dfs(int **G, int *DFN, int n, int num, int u);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    int **G = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (int*)malloc(n * sizeof(int));
        for (int j = 1; j <= n; j++)
        {
            G[i][j] = 0;
        }
    }

    int *DFN = (int*)malloc((n + 1) * sizeof(int));
    for (int i = 1; i <= n; i++)
    {
        DFN[i] = -1;
    }

    for (int i = 0; i < m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        G[a][b] = G[b][a] = 1;
    }

    int num = 1, cnt = 0;
    for (int u = 1; u <= n; u++)
    {
        if (DFN[u] < 0)
        {
            dfs(G, DFN, n, num, u);
            cnt++;
        }
    }

    printf("%d\n", cnt);

    return 0;
}

void dfs(int **G, int *DFN, int n, int num, int u)
{
    DFN[u] = num;
    num++;

    for (int v = 1; v <= n; v++)
    {
        if (G[u][v] == 1)
        {
            if (DFN[v] < 0)
            {
                dfs(G, DFN, n, num, v);
            }
        }
    }
}