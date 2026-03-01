#include <stdio.h>

int max_f(int A[], int n, int i, int C);

int main()
{
    int n = 0, C = 0, max = 0;
    int A[100] = {};

    scanf("%d %d", &n, &C);

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);
    }

    for (int i = 0; i < n; i++)
    {
        int temp = max_f(A, n, i, C);

        if (temp > max)
        {
            max = temp;
        }
    }

    printf("%d\n", max);

    return 0;
}

int max_f(int A[], int n, int i, int C)
{
    int max = 0, sum = 0;

    for (i; i < n; i++)
    {
        sum += A[i];
        max++;

        if (sum > C)
        {
            max -= 1;
        }
    }

    return max;
}