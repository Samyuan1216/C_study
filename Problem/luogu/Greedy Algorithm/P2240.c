#include <stdio.h>
#include <stdlib.h>

struct Data
{
    int m;
    int v;
    float n;
};
typedef struct Data Gold;

int main()
{
    int N = 0, T = 0;
    scanf("%d %d", &N, &T);

    Gold* x = (Gold*)malloc(N * sizeof(Gold));
    for (int i = 0; i < N; i++)
    {
        scanf("%d %d", &x[i].m, &x[i].v);

        x[i].n = (float)x[i].v / x[i].m;
    }

    for (int i = 1; i < N; i++)
    {
        Gold temp = x[i];
        int j = i - 1;
        for (j; j >= 0 && x[j].n < temp.n; j--)
        {
            x[j + 1] = x[j];
        }

        x[j + 1] = temp;
    }

    float sum = 0;
    for (int i = 0; i < N && T > 0; i++)
    {
        if (x[i].m <= T)
        {
            sum += x[i].v;
            T -= x[i].m;
        }
        else
        {
            sum += T * x[i].n;
            T = 0;
        }
    }

    printf("%.2f\n", sum);

    return 0;
}