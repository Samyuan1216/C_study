/*
 * @lc app=leetcode.cn id=940 lang=c
 *
 * [940] 不同的子序列 II
 */

// @lc code=start
#include <stdlib.h>

int distinctSubseqII(char* s)
{
    int *cnt = (int*)calloc(26, sizeof(int));

    int mod = 1000000007;
    int all = 1, newadd = 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        newadd = (all - cnt[s[i] - 'a'] + mod) % mod;
        all = (all + newadd) % mod;
        cnt[s[i] - 'a'] = (cnt[s[i] - 'a'] + newadd) % mod;
    }

    return (all - 1 + mod) % mod;
}
// @lc code=end

