#include <stdio.h>
#include <stdlib.h>

int subarray(int *A, int K);
int head(int a);
int tail(int a);

int main()
{
    int K = 0;
    scanf("%d", &K);

    int A[100010] = {};
    for (int i = 0; i < K; i++)
    {
        scanf("%d", &A[i]);
    }

    int max = subarray(A, K);

    printf("%d\n", K - max);

    return 0;
}

int subarray(int *A, int K)
{
    int S[10] = {};

    if (K > 0)
    {
        S[tail(A[0])]++;
    }

    for (int i = 1; i < K; i++)
    {
        int t = S[head(A[i])] + 1;

        if (t > S[tail(A[i])])
        {
            S[tail(A[i])] = t;
        }
    }

    int max = 0;
    for (int i = 0; i < 10; i++)
    {
        if (S[i] > max)
        {
            max = S[i];
        }
    }

    return max;
}

int head(int a)
{
    while (a >= 10)
    {
        a /= 10;
    }

    return a;
}

int tail(int a)
{
    return a % 10;
}