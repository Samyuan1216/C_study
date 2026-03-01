#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int max(int a, int b);

int main()
{
    int n = 0;
    scanf("%d", &n);

    int *a = (int*)malloc(n * sizeof(int)), *b = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
        b[i] = 0;
    }

    int sum = INT_MIN;
    for (int i = 0; i < n; i++)
    {
        if (i == 0)
        {
            b[i] = a[i];
        }
        else
        {
            b[i] = max(b[i - 1] + a[i], a[i]);
        }

        sum = max(sum, b[i]);
    }

    printf("%d\n", sum);

    return 0;
}

int max(int a, int b)
{
    return a > b? a: b;
}