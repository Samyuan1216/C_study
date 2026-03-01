#include <stdio.h>

int max_f(int A[], int n, int m);

int main()
{
    int n = 0, m = 0;
    int max = 0;
    int A[100] = {};

    scanf("%d %d", &n, &m);

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);
    }

    for (int i = 1; i <= m; i++)
    {
        int temp = max_f(A, n, i);

        if (temp > max)
        {
            max = temp;
        }
    }

    printf("%d\n", max);

    return 0;
}

int max_f(int A[], int n, int m)
{
    int max = 0;

    for (int i = 0; i < n - m + 1; i++)
    {
        int temp = 0;

        for (int j = i; j < i + m; j++)
        {
            temp += A[j];
        }

        if (temp > max)
        {
            max = temp;
        }
    }

    return max;
}