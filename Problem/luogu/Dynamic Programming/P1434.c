#include <stdio.h>
#include <stdlib.h>

int ice(int **x, int R, int C);
int ice_aux(int **x, int **s, int R, int C, int i, int j);
int sort(int **s, int R, int C);

int main()
{
    int R = 0, C = 0;
    scanf("%d %d", &R, &C);

    if (R == 0 || C == 0)
    {
        printf("%d", 0);
        
        return 0;
    }

    int **x = (int**)malloc(R * sizeof(int*));
    for (int i = 0; i < R; i++)
    {
        x[i] = (int*)malloc(C * sizeof(int));
        for (int j = 0; j < C; j++)
        {
            scanf("%d", &x[i][j]);
        }
    }

    int sum = ice(x, R, C);
    printf("%d\n", sum);

    return 0;
}

int ice(int **x, int R, int C)
{
    int **s = (int**)malloc(R * sizeof(int*));
    for (int i = 0; i < R; i++)
    {
        s[i] = (int*)malloc(C * sizeof(int));
        for (int j = 0; j < C; j++)
        {
            s[i][j] = 0;
        }
    }

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            ice_aux(x, s, R, C, i, j);
        }
    }

    int max = sort(s, R, C);

    return max;
}

int ice_aux(int **x, int **s, int R, int C, int i, int j)
{
    if (i < 0 || i >= R || j < 0 || j >= C)
    {
        return 0;
    }
    else if (s[i][j] > 0)
    {
        return s[i][j];
    }

    int max = 1;
    if (i > 0 && x[i][j] < x[i - 1][j])
    {
        int sum0 = ice_aux(x, s, R, C, i - 1, j) + 1;
        if (sum0 > max)
        {
            max = sum0;
        }
    }

    if (j < C - 1 && x[i][j] < x[i][j + 1])
    {
        int sum1 = ice_aux(x, s, R, C, i, j + 1) + 1;
        if (sum1 > max)
        {
            max = sum1;
        }
    }

    if (i < R - 1 && x[i][j] < x[i + 1][j])
    {
        int sum2 = ice_aux(x, s, R, C, i + 1, j) + 1;
        if (sum2 > max)
        {
            max = sum2;
        }
    }

    if (j > 0 && x[i][j] < x[i][j - 1])
    {
        int sum3 = ice_aux(x, s, R, C, i, j - 1) + 1;
        if (sum3 > max)
        {
            max = sum3;
        }
    }

    s[i][j] = max;

    return max;
}

int sort(int **s, int R, int C)
{
    int *a = (int*)malloc(R * C * sizeof(int));
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            a[i * C + j] = s[i][j];
        }
    }

    for (int i = 1; i < R * C; i++)
    {
        int x = a[i];
        for (int j = i - 1; j >= 0; j--)
        {
            if (x < a[j])
            {
                break;
            }

            a[j + 1] = a[j];
            a[j] = x;
        }
    }

    return a[0];
}