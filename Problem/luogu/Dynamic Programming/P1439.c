#include <stdio.h>
#include <stdlib.h>

int max(int a, int b)
{
    return a > b? a: b;
}

int main()
{
    int n = 0;
    scanf("%d", &n);

    int *P1 = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &P1[i]);
    }

    int *P2 = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &P2[i]);
    }

    int *dp = (int*)calloc(n + 1, sizeof(int));

    for(int i = 1; i <= n; i++)
    {
        int leftup = 0, backup = 0;
        for (int j = 1; j <= n; j++)
        {
            backup = dp[j];
            if (P1[i - 1] == P2[j - 1])
            {
                dp[j] = 1 + leftup;
            }
            else
            {
                dp[j] = max(dp[j], dp[j - 1]);
            }

            leftup = backup;
        }
    }

    printf("%d\n", dp[n]);

    return 0;
}