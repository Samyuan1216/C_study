#include <stdio.h>
#include <stdlib.h>

int number_Truangles(int **t, int r);
int max(int a, int b);

int main()
{
    int r = 0;
    scanf("%d", &r);

    int **t = (int**)malloc(r * sizeof(int*));
    for (int i = 0; i < r; i++)
    {
        t[i] = (int*)malloc((i + 1) * sizeof(int));
        for (int j = 0; j <= i; j++)
        {
            scanf("%d", &t[i][j]);
        }
    }

    int sum = number_Truangles(t, r);
    printf("%d", sum);

    return 0;
}

int number_Truangles(int **t, int r)
{
    int **s = (int**)malloc(r * sizeof(int*));
    for (int i = 0; i < r; i++)
    {
        s[i] = (int*)malloc((i + 1) * sizeof(int));
        for (int j = 0; j <= i; j++)
        {
            s[i][j] = 0;
        }
    }

    for (int i = 0; i < r; i++)
    {
        s[r - 1][i] = t[r - 1][i];
    }

    for (int i = r - 2; i >= 0; i--)
    {
        for (int j = 0; j <= i; j++)
        {
            s[i][j] = max(t[i][j] + s[i + 1][j], t[i][j] + s[i + 1][j + 1]);
        }
    }

    return s[0][0];
}

int max(int a, int b)
{
    return a > b? a: b;
}