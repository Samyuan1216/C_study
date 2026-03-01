/*
 * @lc app=leetcode.cn id=509 lang=c
 *
 * [509] 斐波那契数
 */

// @lc code=start
#include <stdlib.h>

int fib_Aux(int *S, int n);

int fib0(int n)
{
    if (n == 0)
    {
        return 0;
    }
    else if (n == 1)
    {
        return 1;
    }

    return fib0(n - 1) + fib0(n - 2);
}

int fib(int n)
{
    int *S = (int*)calloc((n + 1), sizeof(int));
    int sum = fib_Aux(S, n);

    free(S);

    return sum;
}

int fib_Aux(int *S, int n)
{
    if (n == 0)
    {
        return 0;
    }
    else if (n == 1)
    {
        return 1;
    }
    else if (S[n] > 0)
    {
        return S[n];
    }

    int sum = fib_Aux(S, n - 1) + fib_Aux(S, n - 2);
    S[n] = sum;

    return sum;
}

int fib2(int n)
{
    int *S = (int*)malloc((n + 1) * sizeof(int));
    S[0] = 0;
    
    if (n >= 1)
    {
        S[1] = 1;
    }

    for (int i = 2; i <= n; i++)
    {
        S[i] = S[i - 1] + S[i - 2];
    }

    return S[n];
}

int fib3(int n)
{
    if (n == 0)
    {
        return 0;
    }
    else if (n == 1)
    {
        return 1;
    }

    int sum = 0;
    for (int i = 2, lastlast = 0, last = 1; i <= n; i++)
    {
        sum = last + lastlast;
        lastlast = last;
        last = sum;
    }

    return sum;
}
// @lc code=end

