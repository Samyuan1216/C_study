#include <stdio.h>
#include <stdlib.h>

int **init(int n);
void AddEdge(int **G, int u, int v, int dist);
void dfs(int **G, int *DFN, int u, int n, int num);

int main()
{
    int n = 0;
    scanf("%d", &n);

    int num = 1;
    int *DFN = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        DFN[i] = -1;
    }

    int **G = init(n);

    int m = 0;
    scanf("%d", &m);

    for (int i = 0; i < m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        AddEdge(G, a, b, 1);
    }

    for (int u = 0; u < n; u++)
    {
        if (DFN[u] < 0)
        {
            dfs(G, DFN, u, n, num);
        }
    }

    return 0;
}

int **init(int n)
{
    int **G = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
    {
        G[i] = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++)
        {
            G[i][j] = INT_MAX;
        }
    }

    return G;
}

void AddEdge(int **G, int u, int v, int dist)
{
    G[u][v] = G[v][u] = dist;
}

void dfs(int **G, int *DFN, int u, int n, int num)
{
    DFN[u] = num;
    num++;

    for (int v = 0; v < n; v++)
    {
        if (G[u][v] == 1)
        {
            if (DFN[v] < 0)
            {
                printf("(%d %d)\n",u, v);
                dfs(G, DFN, v, n, num);
            }
        }
    }
}