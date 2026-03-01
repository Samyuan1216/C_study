#include <stdio.h>
#include <stdlib.h>

int stone(int *m, int N);

int main()
{
    int N = 0;
    scanf("%d", &N);

    int *m = (int*)malloc(N * sizeof(int));
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &m[i]);
    }

    int sum = stone(m, N);
    printf("%d\n", sum);

    return 0;
}

int stone(int *m, int N)
{
    if (N == 0)
    {
        return 0;
    }

    int **s = (int**)malloc(N * sizeof(int*));
    for (int i = 0; i < N; i++)
    {
        s[i] = (int*)malloc(N * sizeof(int));
        for (int j = 0; j < N; j++)
        {
            s[i][j] = 0x7fffffff;
        }

        s[i][i] = 0;
    }

    for (int l = 2; l <= N; l++)
    {
        for (int i = 0; i < N - l + 1; i++)
        {
            int j = i + l - 1;

            int sum = 0;
            for (int k = i; k <= j; k++)
            {
                sum += m[k];
            }

            for (int k = i; k < j; k++)
            {
                int t = s[i][k] + s[k + 1][j];
                if (t < s[i][j])
                {
                    s[i][j] = t;
                }
            }

            s[i][j] += sum;
        }
    }

    return s[0][N - 1];
}