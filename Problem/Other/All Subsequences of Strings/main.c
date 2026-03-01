#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _Set *Set;
typedef Set PtrToSet;
struct _Set
{
    char *s;
    PtrToSet next;
};

Set DFS(char s[], int i, char path[], int size, Set set);
Set add(Set set, char path[], int size);

int main()
{
    char S[11] = {}, path[11] = {};
    
    int i = 0;
    char c = '\0';
    for (c = getchar(), i; c != '\n'; c = getchar(), i++)
    {
        S[i] = c;
    }

    Set set = NULL;

    int n = strlen(S);
    set = DFS(S, 0, path, 0, set);

    for (Set t = set; t != NULL; t = t->next)
    {
        puts(t->s);
    }

    return 0;
}

Set DFS(char s[], int i, char path[], int size, Set set)
{
    if (i == strlen(s))
    {
        set = add(set, path, size);
    }
    else
    {
        path[size] = s[i];
        set = DFS(s, i + 1, path, size + 1, set);
        set = DFS(s, i + 1, path, size, set);
    }

    return set;
}

Set add(Set set, char path[], int size)
{
    for (Set t = set; t != NULL; t = t->next)
    {
        int t_n = strlen(t->s), path_n = strlen(path);
        if (t_n == path_n)
        {
            int i = 0;
            for (i; i < t_n; i++)
            {
                if (t->s[i] != path[i])
                {
                    break;
                }
            }

            if (i == t_n)
            {
                return set;
            }
        }
    }

    Set u = (Set)malloc(sizeof(struct _Set));
    u->s = (char*)calloc(size + 1, sizeof(char));
    strncpy(u->s, path, size);
    u->next = set;
    set = u;

    return set;
}