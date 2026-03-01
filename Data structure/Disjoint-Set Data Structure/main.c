#include <stdio.h>
#include <stdlib.h>

typedef struct _Set *Set;
typedef struct _Node *PtrToNode;
struct _Node
{
    int k;
    Set n;
};
typedef PtrToNode Node;

typedef struct _Set *PtrToSet;
struct _Set
{
    Node k;
    int rank;
    PtrToSet p;
};

void Make_Set(Node x);
void Union(Node x, Node y);
void Link(Node x, Node y);
Set Find_Set(Node x);

int main()
{
    int n = 0;
    scanf("%d", &n);

    Node *G = (Node*)malloc(n * sizeof(Node));
    for (int i = 0; i < n; i++)
    {
        G[i] = (Node)malloc(sizeof(struct _Node));
        G[i]->k = i;
        Make_Set(G[i]);
    }

    Union(G[2], G[4]);
    Union(G[1], G[3]);

    return 0;
}

void Make_Set(Node x)
{
    Set n = (Set)malloc(sizeof(struct _Set));
    n->p = n;
    n->k = x;
    n->rank = 0;

    x->n = n;
}

void Union(Node x, Node y)
{
    Link(Find_Set(x)->k, Find_Set(y)->k);
}

void Link(Node x, Node y)
{
    if (x->n->rank > y->n->rank)
    {
        y->n->p = x->n;
    }
    else
    {
        x->n->p = y->n;

        if (x->n->rank == y->n->rank)
        {
            y->n->rank++;
        }
    }
}

Set Find_Set(Node x)
{
    if (x->n->p != x->n)
    {
        x->n->p = Find_Set(x->n->p->k);
    }

    return x->n->p;
}