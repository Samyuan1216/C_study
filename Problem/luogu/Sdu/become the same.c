#include <stdio.h>

void sort(int A[], int n);
int min(int A[], int n);

int main()
{
    int m = 0;
    int A[100] = {};
    int n = 0;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);
    }

    sort(A, n);

    m = min(A, n);

    printf("%d\n", m);

    return 0;
}

void sort(int A[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int x = A[i + 1];

        int j = i;
        for (j; A[j] > x; j--)
        {
            A[j + 1] = A[j];
        }

        A[j + 1] = x;
    }
}

int min(int A[], int n)
{
    int max = 0, min = 0, sum = 0, x = A[0];

    for (int i = 0; i < n; i++)
    {
        if (x == A[i])
        {
            sum++;
        }
        else
        {
            if (sum > max)
            {
                max = sum;
            }

            sum = 0;
            x = A[i];
        }
    }

    if (sum > max)
    {
        max = sum;
    }

    min = n - max;

    return min;
}