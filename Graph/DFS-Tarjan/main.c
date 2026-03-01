#include <stdio.h>
#include <stdlib.h>

void dfs(int **G, int *DFN, int *Low, int n, int *Num, int i, int p);
int min(int a, int b);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    int **G = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (int*)malloc((n + 1) * sizeof(int));
        for (int j = 1; j <= n; j++)
        {
            G[i][j] = 0;
        }
    }

    for (int i = 0; i < m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        G[a][b] = G[b][a] = 1;
    }

    int *DFN = (int*)malloc((n + 1) * sizeof(int));
    int *Low = (int*)malloc((n + 1) * sizeof(int));
    for (int i = 1; i <= n; i++)
    {
        DFN[i] = 0;
        Low[i] = 0;
    }

    int *Num = (int*)malloc(sizeof(int));
    *Num = 1;

    dfs(G, DFN, Low, n, Num, 1, 0);

    return 0;
}

void dfs(int **G, int *DFN, int *Low, int n, int *Num, int i, int p)
{
    Low[i] = DFN[i] = *Num;
    (*Num)++;

    int t = 0;
    for (int j = 1; j <= n; j++)
    {
        if (G[i][j] != 0)
        {
            if (DFN[j] == 0)
            {
                if (p == 0)
                {
                    t++;
                }

                dfs(G, DFN, Low, n, Num, j, i);
                Low[i] = min(Low[i], Low[j]);
            }
            else if (j != p)
            {
                Low[i] = min(Low[i], DFN[j]);
            }
        }
    }

    if (p == 0)
    {
        if (t >= 2)
        {
            printf("%d", DFN[1]);
        }
    }
    else
    {
        for (int j = 1; j <= n; j++)
        {
            if (G[i][j] != 0 && j != p && DFN[i] <= Low[j])
            {
                printf("%d ", DFN[i]);
                break;
            }
        }
    }
}

int min(int a, int b)
{
    return a < b? a: b;
}

/*
11 14
1 2
1 3
1 4
2 3
4 5
4 6
4 7
5 6
6 7
6 8
6 9
8 9
9 10
10 11
*/