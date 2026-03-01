#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int max(int a, int b)
{
    return a > b? a: b;
}

int main()
{
    char s[1000] = {};
    scanf("%s", s);

    int n = strlen(s);
    int *dp = (int*)calloc(n, sizeof(int));

    for (int l = n - 1, leftdown = 0, backup = 0; l >= 0; l--)
    {
        dp[l] = 1;
        if (l + 1 < n)
        {
            leftdown = dp[l + 1];
            dp[l + 1] = (s[l] == s[l + 1]? 2: 1);
        }

        for (int r = l + 2; r < n; r++)
        {
            backup = dp[r];
            if (s[l] == s[r])
            {
                dp[r] = leftdown + 2;
            }
            else
            {
                dp[r] = max(dp[r], dp[r - 1]);
            }

            leftdown = backup;
        }
    }

    printf("%d\n", n - dp[n - 1]);

    return 0;
}