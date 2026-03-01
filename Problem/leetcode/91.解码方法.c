/*
 * @lc app=leetcode.cn id=91 lang=c
 *
 * [91] 解码方法
 */

// @lc code=start
#include <stdlib.h>
#include <string.h>

int f0(char *s, int i);
int f(char *s, int i, int *save);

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

    int ans = 0;
    if (s[i] == '0')
    {
        ans = 0;
    }
    else
    {
        ans = f0(s, i + 1);
        if (i + 1 < strlen(s) && ((s[i] - '0') * 10 + (s[i + 1] - '0')) <= 26)
        {
            ans += f0(s, i + 2);
        }
    }

    return ans;
}

int numDecodings(char* s)
{
    int *save = (int*)malloc(strlen(s) * sizeof(int));
    for (int i = 0; i < strlen(s); i++)
    {
        save[i] = -1;
    }

    return f(s, 0, save);
}

int f(char *s, int i, int *save)
{
    if (i == strlen(s))
    {
        return 1;
    }
    else if (save[i] >= 0)
    {
        return save[i];
    }

    int ans = 0;
    if (s[i] == '0')
    {
        ans = 0;
    }
    else
    {
        ans = f(s, i + 1, save);
        if (i + 1 < strlen(s) && ((s[i] - '0') * 10 + (s[i + 1] - '0')) <= 26)
        {
            ans += f(s, i + 2, save);
        }
    }

    save[i] = ans;

    return ans;
}

int numDecodings2(char* s)
{
    int *save = (int*)malloc((strlen(s) + 1) * sizeof(int));
    save[strlen(s)] = 1;

    for (int i = strlen(s) - 1; i >= 0; i--)
    {
        if (s[i] == '0')
        {
            save[i] = 0;
        }
        else
        {
            save[i] = save[i + 1];
            if (i + 1 < strlen(s) && ((s[i] - '0') * 10 + (s[i + 1] - '0') <= 26))
            {
                save[i] += save[i + 2];
            }
        }
    }

    return save[0];
}

int numDecodings3(char* s)
{
    int now = 0;
    for (int i = strlen(s) - 1, last = 1, lastlast = 1; i >= 0; i--)
    {
        if (s[i] == '0')
        {
            now = 0;
        }
        else
        {
            now = last;
            if (i + 1 < strlen(s) && ((s[i] - '0') * 10 + (s[i + 1] - '0') <= 26))
            {
                now += lastlast;
            }
        }

        lastlast = last;
        last = now;
    }

    return now;
}
// @lc code=end

