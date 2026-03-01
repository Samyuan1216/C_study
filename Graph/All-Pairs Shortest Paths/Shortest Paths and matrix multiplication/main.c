#include <stdio.h>
#include <stdlib.h>

int **New_Graph(int n);
void Add_Edge(int **G, int m);
int **Slow_APSP(int **G, int **L0, int n);
int **Faster_APSP(int **G, int n);
void Extend_Shortest_Paths(int **Lr, int **G, int **Lm, int n);
int min(int a, int b);
void Print(int **L, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    int **G = New_Graph(n);
    Add_Edge(G, m);

    // int **L0 = New_Graph(n);
    // int **L = Slow_APSP(G, L0, n);
    int **L = Faster_APSP(G, n);

    Print(L, n);
    
    return 0;
}

int **New_Graph(int n)
{
    int **G = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (int*)malloc((n + 1) * sizeof(int));
        for (int j = 1; j <= n; j++)
        {
            if (i == j)
            {
                G[i][j] = 0;
            }
            else
            {
                G[i][j] = 10000;
            }
        }
    }

    return G;
}

void Add_Edge(int **G, int m)
{
    for (int i = 1; i <= m; i++)
    {
        int a = 0, b = 0, w = 0;
        scanf("%d %d %d", &a, &b, &w);

        G[a][b] = w;
    }
}

int **Slow_APSP(int **G, int **L0, int n)
{
    int **L = NULL, **M = NULL;
    L = L0;

    for (int r = 1; r <= n - 1; r++)
    {
        M = New_Graph(n);
        Extend_Shortest_Paths(L, G, M, n);
        L = M;
    }

    return L;
}

int **Faster_APSP(int **G, int n)
{
    int **L = NULL, **M = NULL;
    L = G;

    int r = 1;
    while (r < n - 1)
    {
        M = New_Graph(n);
        Extend_Shortest_Paths(L, L, M, n);
        r *= 2;
        L = M;
    }

    return L;
}

void Extend_Shortest_Paths(int **Lr, int **G, int **Lm, int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            for (int k = 1; k <= n; k++)
            {
                Lm[i][j] = min(Lm[i][j], Lr[i][k] + G[k][j]);
            }
        }
    }
}

int min(int a, int b)
{
    return a < b? a: b;
}

void Print(int **L, int n)
{
    for (int i = 1; i <= n; i++)
    {
        printf("[ ");
        
        for (int j = 1; j <= n; j++)
        {
            printf("%d ", L[i][j]);
        }

        printf("]\n");
    }
}

/*
5 9
1 2 3
1 3 8
1 5 -4
2 4 1
2 5 7
3 2 4
4 1 2
4 3 -5
5 4 6
*/