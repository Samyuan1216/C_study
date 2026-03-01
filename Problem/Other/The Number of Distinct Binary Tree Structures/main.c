#include <stdio.h>
#include <stdlib.h>

int f1(int n, int m);
int compute1(long long **dp, int n, int m);
int compute2(int n, int m);
int compute3(int n, int m);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    // int ans = f1(n, m);
    // int ans = compute2(n, m);
    int ans = compute3(n, m);
    printf("%d", ans);

    return 0;
}

int f1(int n, int m)
{
    long long **dp = (long long**)malloc((n + 1) * sizeof(long long*));
    for (int i = 0; i <= n; i++)
    {
        dp[i] = (long long*)malloc((m + 1) * sizeof(long long));
        for (int j = 0; j <= m; j++)
        {
            dp[i][j] = -1;
        }
    }

    return compute1(dp, n, m);
}

int compute1(long long **dp, int n, int m)
{
    if (n == 0)
    {
        return 1;
    }

    if (m == 0)
    {
        return 0;
    }

    if (dp[n][m] >= 0)
    {
        return (int)dp[n][m];
    }

    long long ans = 0;
    for (int k = 0; k < n; k++)
    {
        ans = (ans + ((long long)compute1(dp, k, m - 1) * compute1(dp, n - k - 1, m - 1)) % 1000000007) % 1000000007;
    }

    dp[n][m] = ans;

    return (int)ans;
}

int compute2(int n, int m)
{
    long long **dp = (long long**)calloc(n + 1, sizeof(long long*));
    for (int i = 0; i <= n; i++)
    {
        dp[i] = (long long*)calloc(m + 1, sizeof(long long));
    }

    for (int i = 0; i <= m; i++)
    {
        dp[0][i] = 1;
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            for (int k = 0; k < i; k++)
            {
                dp[i][j] = (dp[i][j] + (dp[k][j - 1] * dp[i - k - 1][j - 1]) % 1000000007) % 1000000007;
            }
        }
    }

    return (int)dp[n][m];
}

int compute3(int n, int m)
{
    long long *dp = (long long*)calloc(n + 1, sizeof(long long));
    dp[0] = 1;

    for (int i = 1; i <= m; i++)
    {
        for (int j = n; j >= 1; j--)
        {
            dp[j] = 0;
            for (int k = 0; k < j; k++)
            {
                dp[j] = (dp[j] + (dp[k] * dp[j - k - 1]) % 1000000007) % 1000000007;
            }
        }
    }

    return (int)dp[n];
}