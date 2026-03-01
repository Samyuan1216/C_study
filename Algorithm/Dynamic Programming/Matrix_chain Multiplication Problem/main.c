#include <stdio.h>
#include <stdlib.h>

struct Data
{
    int p[7];
    int length;
};
typedef struct Data *Node;

struct Num
{
    int m[6][6];
    int s[6][6];
};
typedef struct Num * Result;

Result Matrix_Chain_Order(Node p);
void Print_Optimal_Parens(Result r, int i, int j);

int main()
{
    Node p = (Node)malloc(sizeof(struct Data));

    p->length = 7;

    for (int i = 0; i < p->length; i++)
    {
        scanf("%d", &p->p[i]);
    }

    Result r = Matrix_Chain_Order(p);
    Print_Optimal_Parens(r, 1, 6);

    return 0;
}

Result Matrix_Chain_Order(Node p)
{
    int n = p->length - 1;

    Result r = (Result)malloc(sizeof(struct Num));

    for (int i = 0; i < n; i++)
    {
        r->m[i][i] = 0;
    }

    for (int l = 2; l <= n; l++)
    {
        for (int i = 0; i < n - l + 1; i++)
        {
            int j = i + l - 1;
            r->m[i][j] = 1000000;

            for (int k = i; k < j; k++)
            {
                int q = r->m[i][k] + r->m[k + 1][j] + p->p[i] * p->p[k + 1] * p->p[j + 1];

                if (q < r->m[i][j])
                {
                    r->m[i][j] = q;
                    r->s[i][j] = k;
                }
            }
        }
    }

    return r;
}

void Print_Optimal_Parens(Result r, int i, int j)
{
    if (i == j)
    {
        printf("A");
    }
    else
    {
        i--;
        j--;
        printf("(");
        Print_Optimal_Parens(r, i + 1, r->s[i][j] + 1);
        Print_Optimal_Parens(r, r->s[i][j] + 2, j + 1);
        printf(")");
    }
}