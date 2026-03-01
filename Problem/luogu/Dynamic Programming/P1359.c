#include <stdio.h>
#include <stdlib.h>

int DP(int **r, int n);
int DP_AUX(int **r, int *s, int n, int index);

int main()
{
    int n = 0;
    scanf("%d", &n);

    int **r = (int**)malloc((n - 1) * sizeof(int*));
    for (int i = 0; i < n - 1; i++)
    {
        r[i] = (int*)malloc((n - 1 - i) * sizeof(int));
        for (int j = 0; j < n - 1 - i; j++)
        {
            scanf("%d", &r[i][j]);
        }
    }

    int min = DP(r, n);
    printf("%d\n", min);

    return 0;
}

int DP(int **r, int n)
{
    int *s = (int*)calloc(n - 1, sizeof(int));

    return DP_AUX(r, s, n, 0);
}

int DP_AUX(int **r, int *s, int n, int index)
{
    if (index >= n - 1)
    {
        return 0;
    }
    else if (s[index] > 0)
    {
        return s[index];
    }

    int min = 0x7fffffff;
    for (int i = 0; i < (n - 1) - index; i++)
    {
        int t = DP_AUX(r, s, n, index + i + 1) + r[index][i];

        if (t < min)
        {
            min = t;
        }
    }

    s[index] = min;

    return min;
}