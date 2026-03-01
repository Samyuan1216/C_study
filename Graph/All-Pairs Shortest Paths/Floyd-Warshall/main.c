#include <stdio.h>
#include <stdlib.h>

int **New_Graph(int n);
void Add_Edge(int **G, int m);
int **Floyd_Warshall(int **G, int n);
int min(int a, int b);
void Print(int **D, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    int **G = New_Graph(n);
    Add_Edge(G, m);

    int **D = Floyd_Warshall(G, n);
    Print(D, n);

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

int **Floyd_Warshall(int **G, int n)
{
    int **Dl = G;
    for (int k = 1; k <= n; k++)
    {
        int **Dm = New_Graph(n);
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= n; j++)
            {
                Dm[i][j] = min(Dl[i][j], Dl[i][k] + Dl[k][j]);
            }
        }

        Dl = Dm;
    }


    return Dl;
}

int min(int a, int b)
{
    return a < b? a: b;
}

void Print(int **D, int n)
{
    for (int i = 1; i <= n; i++)
    {
        printf("[ ");

        for (int j = 1; j <= n; j++)
        {
            printf("%d ", D[i][j]);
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

6 10
1 5 -1
2 1 1
2 4 2
3 2 2
3 6 -8
4 1 -4
4 5 3
5 2 7
6 2 5
6 3 10
*/