/*
 * @lc app=leetcode.cn id=639 lang=c
 *
 * [639] 解码方法 II
 */

// @lc code=start
#include <stdlib.h>
#include <string.h>

int f0(char *s, int i);
long f(char *s, int i, long *save, int n);

int numDecodings0(char* s)
{
    return f0(s, 0);
}

int f0(char *s, int i)
{
    if (i == strlen(s))
    {
        return 1;
    }
    else if (s[i] == '0')
    {
        return 0;
    }

    long long ans = (s[i] == '*'? 9: 1) * f0(s, i + 1);
    if (i + 1 < strlen(s))
    {
        if (s[i] != '*')
        {
            if (s[i + 1] != '*')
            {
                if ((s[i] - '0') * 10 + (s[i + 1] - '0') <= 26)
                {
                    ans += f0(s, i + 2);
                }
            }
            else
            {
                if (s[i] == '1')
                {
                    ans += f0(s, i + 2) * 9;
                }
                else if (s[i] == '2')
                {
                    ans += f0(s, i + 2) * 6;
                }
            }
        }
        else
        {
            if (s[i + 1] != '*')
            {
                if (s[i + 1] <= '6')
                {
                    ans += f0(s, i + 2) * 2;
                }
                else
                {
                    ans += f0(s, i + 2);
                }
            }
            else
            {
                ans += f0(s, i + 2) * 15;
            }
        }
    }

    return ans % 1000000007;
}

int numDecodings(char* s)
{
    int n = strlen(s);
    long *save = (long*)malloc(n * sizeof(long));
    for (int i = 0; i < n; i++)
    {
        save[i] = -1;
    }

    return f(s, 0, save, n);
}

long f(char *s, int i, long *save, int n)
{
    if (i == n)
    {
        return 1;
    }
    else if (s[i] == '0')
    {
        return 0;
    }
    else if (save[i] != -1)
    {
        return save[i];
    }

    long ans = (s[i] == '*'? 9: 1) * f(s, i + 1, save, n);
    if (i + 1 < n)
    {
        if (s[i] != '*')
        {
            if (s[i + 1] != '*')
            {
                if ((s[i] - '0') * 10 + (s[i + 1] - '0') <= 26)
                {
                    ans += f(s, i + 2, save, n);
                }
            }
            else
            {
                if (s[i] == '1')
                {
                    ans += f(s, i + 2, save, n) * 9;
                }
                else if (s[i] == '2')
                {
                    ans += f(s, i + 2, save, n) * 6;
                }
            }
        }
        else
        {
            if (s[i + 1] != '*')
            {
                if (s[i + 1] <= '6')
                {
                    ans += f(s, i + 2, save, n) * 2;
                }
                else
                {
                    ans += f(s, i + 2, save, n);
                }
            }
            else
            {
                ans += f(s, i + 2, save, n) * 15;
            }
        }
    }

    ans %= 1000000007;
    save[i] = ans;

    return ans;
}

int numDecodings2(char* s)
{
    int n = strlen(s);
    long *save = (long*)malloc((n + 1) * sizeof(long));
    save[n] = 1;

    for (int i = n - 1; i >= 0; i--)
    {
        if (s[i] == '0')
        {
            save[i] = 0;
            continue;
        }

        long ans = (s[i] == '*'? 9: 1) * save[i + 1];
        if (i + 1 < n)
        {
            if (s[i] != '*')
            {
                if (s[i + 1] != '*')
                {
                    if ((s[i] - '0') * 10 + (s[i + 1] - '0') <= 26)
                    {
                        ans += save[i + 2];
                    }
                }
                else
                {
                    if (s[i] == '1')
                    {
                        ans += save[i + 2] * 9;
                    }
                    else if (s[i] == '2')
                    {
                        ans += save[i + 2] * 6;
                    }
                }
            }
            else
            {
                if (s[i + 1] != '*')
                {
                    if (s[i + 1] <= '6')
                    {
                        ans += save[i + 2] * 2;
                    }
                    else
                    {
                        ans += save[i + 2];
                    }
                }
                else
                {
                    ans += save[i + 2] * 15;
                }
            }
        }

        ans %= 1000000007;
        save[i] = ans;
    }

    return save[0];
}

int numDecodings3(char* s)
{
    int n = strlen(s);

    long now = 0, next = 1, nextnext = 0;
    for (int i = n - 1; i >= 0; i--)
    {
        if (s[i] == '0')
        {
            now = 0;
            nextnext = next;
            next = now;

            continue;
        }

        long ans = (s[i] == '*'? 9: 1) * next;
        if (i + 1 < n)
        {
            if (s[i] != '*')
            {
                if (s[i + 1] != '*')
                {
                    if ((s[i] - '0') * 10 + (s[i + 1] - '0') <= 26)
                    {
                        ans += nextnext;
                    }
                }
                else
                {
                    if (s[i] == '1')
                    {
                        ans += nextnext * 9;
                    }
                    else if (s[i] == '2')
                    {
                        ans += nextnext * 6;
                    }
                }
            }
            else
            {
                if (s[i + 1] != '*')
                {
                    if (s[i + 1] <= '6')
                    {
                        ans += nextnext * 2;
                    }
                    else
                    {
                        ans += nextnext;
                    }
                }
                else
                {
                    ans += nextnext * 15;
                }
            }
        }

        ans %= 1000000007;
        now = ans;
        nextnext = next;
        next = now;
    }

    return now;
}
// @lc code=end

