#include <stdio.h>
#include <stdlib.h>

int dfs(int *t, int *m, int T, int M);
int dfs_aux(int *t, int *m, int **S, int T, int M, int n, int v);
int botton(int *t, int *m, int T, int M);
int max(int a, int b);

int main()
{
    int T = 0, M = 0;
    scanf("%d %d", &T, &M);

    int *t = (int*)malloc(M * sizeof(int));
    int *m = (int*)malloc(M * sizeof(int));
    for (int i = 0; i < M; i++)
    {
        scanf("%d %d", &t[i], &m[i]);
    }

    //int sum = dfs(t, m, T, M);
    int sum = botton(t, m, T, M);
    printf("%d\n", sum);

    return 0;
}

int dfs(int *t, int *m, int T, int M)
{
    int **S = (int**)malloc((M) * sizeof(int*));
    for (int i = 0; i < M; i++)
    {
        S[i] = (int*)malloc((T + 1) * sizeof(int));
        for (int j = 0; j <= T; j++)
        {
            S[i][j] = 0;
        }
    }

    return dfs_aux(t, m, S, T, M, 0, T);
}

int dfs_aux(int *t, int *m, int **S, int T, int M, int n, int v)
{
    if (n >= M || v <= 0)
    {
        return 0;
    }

    int sum = 0;
    if (S[n][v] > 0)
    {
        sum = S[n][v];
    }
    else if (t[n] > v)
    {
        sum = dfs_aux(t, m, S, T, M, n + 1, v);
    }
    else
    {
        sum = max(dfs_aux(t, m, S, T, M, n + 1, v), dfs_aux(t, m, S, T, M, n + 1, v - t[n]) + m[n]);
    }

    S[n][v] = sum;

    return S[n][v];
}

int botton(int *t, int *m, int T, int M)
{
    int **S = (int**)malloc((M + 1) * sizeof(int*));
    for (int i = 0; i <= M; i++)
    {
        S[i] = (int*)malloc((T + 1) * sizeof(int));
        for (int j = 0; j <= T; j++)
        {
            S[i][j] = 0;
        }
    }

    for (int i = M - 1; i >= 0; i--)
    {
        for (int j = 0; j <= T; j++)
        {
            if (t[i] > j)
            {
                S[i][j] = S[i + 1][j];
            }
            else
            {
                S[i][j] = max(S[i + 1][j], S[i + 1][j - t[i]] + m[i]);
            }
        }
    }

    return S[0][T];
}

int max(int a, int b)
{
    return a > b? a: b;
}