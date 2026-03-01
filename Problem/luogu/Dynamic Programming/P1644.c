#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    int **dp = (int**)calloc(n + 1, sizeof(int*));
    for (int i = 0; i <= n; i++)
    {
        dp[i] = (int*)calloc(m + 1, sizeof(int));
    }

    dp[0][0] = 1;

    for (int i = 0; i <= m; i++)
    {
        for (int j = 0; j <= n; j++)
        {
            if (j - 1 >= 0 && i - 2 >= 0)
            {
                dp[j][i] += dp[j - 1][i - 2];
            }

            if (j + 1 <= n && i - 2 >= 0)
            {
                dp[j][i] += dp[j + 1][i - 2];
            }

            if (j - 2 >= 0 && i - 1 >= 0)
            {
                dp[j][i] += dp[j - 2][i - 1];
            }

            if (j + 2 <= n && i - 1 >= 0)
            {
                dp[j][i] += dp[j + 2][i - 1];
            }
        }
    }

    printf("%d\n", dp[n][m]);

    return 0;
}