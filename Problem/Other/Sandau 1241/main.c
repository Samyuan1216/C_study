#include <stdio.h>
#include <stdlib.h>

int longest(int *a, int *b, int n);
int longest_aux(int *a, int *b, int **S, int i, int j);

int main()
{
    int n = 0;
    scanf("%d", &n);

    int *a = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    int *b = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &b[i]);
    }

    int l = longest(a, b, n);

    printf("%d", l);

    return 0;
}

int longest(int *a, int *b, int n)
{
    int **S = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 0; i <= n; i++)
    {
        S[i] = (int*)malloc((n + 1) * sizeof(int));
        for (int j = 0; j <= n; j++)
        {
            S[i][j] = -1;
        }
    }

    for (int i = 0; i <= n; i++)
    {
        S[0][i] = 0;
        S[i][0] = 0;
    }

    return longest_aux(a, b, S, n, n);
}

int longest_aux(int *a, int *b, int **S, int i, int j)
{
    if (S[i][j] >= 0)
    {
        return S[i][j];
    }

    if (a[i - 1] == b[j - 1])
    {
        S[i][j] = longest_aux(a, b, S, i - 1, j - 1) + 1;
    }
    else if (longest_aux(a, b, S, i - 1, j) >= longest_aux(a, b, S, i, j - 1))
    {
        S[i][j] = longest_aux(a, b, S, i - 1, j);
    }
    else
    {
        S[i][j] = longest_aux(a, b, S, i, j - 1);
    }

    return S[i][j];
}