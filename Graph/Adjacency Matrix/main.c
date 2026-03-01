#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int **init(int n);
void AddEdge(int **G, int u, int v, int dist);

int main()
{
    int n = 0;
    scanf("%d", &n);

    int **G = init(n);
    AddEdge(G, 0, 3, 1);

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