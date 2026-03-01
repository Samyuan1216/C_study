#include <stdio.h>
#include <string.h>

int main()
{
    char s[110] = {};
    int dp[110] = {};
    scanf("%s", s);

    int n = strlen(s);
    for (int i = 0; i < n; i++)
    {
        if (s[i] == ')' || s[i] == ']')
        {
            int j = i - 1;
            while (j >= 0 && ((s[j] != '(' && s[j] != '[') || dp[j] != 0))
            {
                j--;
            }

            if (j >= 0)
            {
                if (s[i] == ')' && s[j] == '(')
                {
                    dp[i] = dp[j] = 1;
                }

                if (s[i] == ']' && s[j] == '[')
                {
                    dp[i] = dp[j] = 1;
                }
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (dp[i] > 0)
        {
            printf("%c", s[i]);
        }
        else
        {
            if (s[i] == '(' || s[i] == ')')
            {
                printf("()");
            }

            if (s[i] == '[' || s[i] == ']')
            {
                printf("[]");
            }
        }
    }

    printf("\n");

    return 0;
}