#include <stdio.h>
#include <stdlib.h>

long long max(long long a, long long b);

int main()
{
    int t = 0, m = 0;
    scanf("%d %d", &t, &m);

    long long *dp = (int*)calloc(t + 1, sizeof(long long));
    int *time = (int*)malloc(m * sizeof(int));
    int *value = (int*)malloc(m * sizeof(int));
    for (int i = 0; i < m; i++)
    {
        scanf("%d %d", &time[i], &value[i]);
    }

    for (int i = t - 1; i >= 0; i--)
    {
        long long maxi = 0;
        for (int j = 0; j < m; j++)
        {
            if (time[j] + i <= t)
            {
                maxi = max(maxi, value[j] + dp[time[j] + i]);
            }
        }

        dp[i] = maxi;
    }

    printf("%lld\n", dp[0]);

    return 0;
}

long long max(long long a, long long b)
{
    return a > b? a: b;
}