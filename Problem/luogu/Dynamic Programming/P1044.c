#include <stdio.h>
#include <stdlib.h>

int DP(int n);
int DP_AUX(int **s, int n, int push, int pop);

int main()
{
    int n = 0;
    scanf("%d", &n);

    int sum = DP(n);
    printf("%d\n", sum);

    return 0;
}

int DP(int n)
{
    int **s = (int**)calloc(n, sizeof(int*));
    for (int i = 0; i < n; i++)
    {
        s[i] = (int*)calloc(n, sizeof(int));
    }

    return DP_AUX(s, n, 0, 0);
}

int DP_AUX(int **s, int n, int push, int pop)
{
    if (push == n)
    {
        return 1;
    }
    else if (pop + push == n)
    {
        return 1;
    }
    else if (s[push][pop] > 0)
    {
        return s[push][pop];
    }

    int sum = 0;
    sum += DP_AUX(s, n, push, pop + 1);

    if (pop > 0)
    {
        sum += DP_AUX(s, n, push + 1, pop - 1);
    }

    s[push][pop] = sum;

    return sum;
}