/*
 * @lc app=leetcode.cn id=726 lang=c
 *
 * [726] 原子的数量
 */

// @lc code=start
#include <stdlib.h>
#include <string.h>

typedef struct _Node *Node;
typedef Node PtrToNode;

typedef struct _Tree *Tree;

struct _Node
{
    char name[20];
    int num;
    PtrToNode left;
    PtrToNode right;
};

struct _Tree
{
    Node root;
};

Tree f(char *formula, int *where);
void Insert_Tree(Tree T, char c[], int cur);
void Add(Tree T, Node u, int cur);
void To_String(char *result, Node u);

char* countOfAtoms(char* formula)
{
    int *where = (int*)malloc(sizeof(int));
    *where = 0;

    Tree T = f(formula, where);

    char *result = (char*)calloc(10000, sizeof(char));
    To_String(result, T->root);

    return result;
}

Tree f(char *formula, int *where)
{
    int cur = 0;
    Tree T = (Tree)calloc(1, sizeof(struct _Tree));
    char c[20] = {};

    while (*where < strlen(formula) && formula[*where] != ')')
    {
        if (formula[*where] >= 'A' && formula[*where] <= 'Z')
        {
            if (cur > 0 || c[0] != '\0')
            {
                if (cur == 0)
                {
                    cur = 1;
                }

                Insert_Tree(T, c, cur);
                memset(c, '\0', sizeof(c));
                cur = 0;
            }

            c[0] = formula[*where];
        }
        else if (formula[*where] >= 'a' && formula[*where] <= 'z')
        {
            c[strlen(c)] = formula[*where];
        }
        else if (formula[*where] >= '0' && formula[*where] <= '9')
        {
            cur = cur * 10 + formula[*where] - '0';
        }
        else if (formula[*where] == '(')
        {
            if (cur > 0 || c[0] != '\0')
            {
                if (cur == 0)
                {
                    cur = 1;
                }

                Insert_Tree(T, c, cur);
                memset(c, '\0', sizeof(c));
                cur = 0;
            }

            (*where)++;
            Tree next = f(formula, where);
            
            while (formula[*where + 1] >= '0' && formula[*where + 1] <= '9')
            {
                (*where)++;
                cur = cur * 10 + formula[*where] - '0';
            }

            if (cur == 0)
            {
                cur = 1;
            }

            Add(T, next->root, cur);
            cur = 0;
        }

        (*where)++;
    }

    if (cur > 0 || c[0] != '\0')
    {
        if (cur == 0)
        {
            cur = 1;
        }

        Insert_Tree(T, c, cur);
        memset(c, '\0', sizeof(c));
        cur = 0;
    }

    return T;
}

void Insert_Tree(Tree T, char c[], int cur)
{
    Node x = T->root, y = NULL;
    while (x != NULL && strcmp(x->name, c) != 0)
    {
        y = x;
        if (strcmp(x->name, c) < 0)
        {
            x = x->right;
        }
        else
        {
            x = x->left;
        }
    }

    if (x == NULL)
    {
        Node t = (Node)malloc(sizeof(struct _Node));
        strcpy(t->name, c);
        t->num = cur;
        t->left = NULL;
        t->right = NULL;

        if (T->root == NULL)
        {
            T->root = t;
        }
        else if (strcmp(y->name, t->name) < 0)
        {
            y->right = t;
        }
        else
        {
            y->left = t;
        }
    }
    else if (strcmp(x->name, c) == 0)
    {
        x->num += cur;
    }
}

void Add(Tree T, Node u, int cur)
{
    if (u != NULL)
    {
        Add(T, u->left, cur);
        Add(T, u->right, cur);

        Insert_Tree(T, u->name, u->num * cur);
        free(u);
    }
}

void To_String(char *result, Node u)
{
    if (u != NULL)
    {
        To_String(result, u->left);

        for (int i = 0; i < strlen(u->name); i++)
        {
            result[strlen(result)] = u->name[i];
        }

        int t = u->num, cnt = 0;
        for (cnt; t > 0; cnt++)
        {
            t /= 10;
        }

        for (int i = 1; i <= cnt; i++)
        {
            if (u->num == 1)
            {
                break;
            }

            int num = 1;
            for (int j = 1; j <= cnt - i; j++)
            {
                num *= 10;
            }

            result[strlen(result)] = u->num / num % 10 + '0';
        }

        To_String(result, u->right);
    }
}
// @lc code=end

