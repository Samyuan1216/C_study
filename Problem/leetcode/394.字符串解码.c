/*
 * @lc app=leetcode.cn id=394 lang=c
 *
 * [394] 字符串解码
 */

// @lc code=start
#include <stdlib.h>
#include <string.h>

typedef struct _Link *Link;
typedef Link PtrToLink;

struct _Link
{
    char c;
    PtrToLink next;
};

void f(char *s, int *where, char *path);

char* decodeString(char* s)
{
    char *path = (char*)calloc(10000, sizeof(char));

    int *where = (int*)malloc(sizeof(int));
    *where = 0;

    f(s, where, path);
    
    return path;
}

void f(char *s, int *where, char *path)
{
    int cur = 0;

    while (*where < strlen(s) && s[*where] != ']')
    {
        if (s[*where] >= 'a' && s[*where] <= 'z')
        {
            path[strlen(path)] = s[*where];
        }
        else if (s[*where] >= '0' && s[*where] <= '9')
        {
            cur = cur * 10 + s[*where] - '0';
        }
        else if (s[*where] == '[')
        {
            int t = *where + 1;
            for (cur; cur > 0; cur--)
            {
                *where = t;
                f(s, where, path);
            }
        }

        (*where)++;
    }
}
// @lc code=end

