#include <stdio.h>
#include <stdlib.h>

int longest(int *x, int n);
int longest_aux(int *x, int *s, int n, int i);

int main()
{
    int n = 0;
    scanf("%d", &n);

    int *x = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &x[i]);
    }

    int sum = longest(x, n);
    printf("%d", sum);

    return 0;
}

int longest(int *x, int n)
{
    int *s = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        s[i] = 0;
    }

    for (int i = n - 1; i >= 0; i--)
    {
        longest_aux(x, s, n, i);
    }

    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        int t = s[i];
        if (t > sum)
        {
            sum = t;
        }
    }

    return sum;
}

int longest_aux(int *x, int *s, int n, int i)
{
    if (i >= n)
    {
        return 0;
    }
    else if (s[i] > 0)
    {
        return s[i];
    }

    int sum = 1;
    for (int j = i + 1; j < n; j++)
    {
        if (x[i] < x[j])
        {
            int t = longest_aux(x, s, n, j) + 1;
            if (t > sum)
            {
                sum = t;
            }
        }
    }

    s[i] = sum;

    return sum;
}