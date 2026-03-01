#include <stdio.h>
#include <stdlib.h>

typedef struct _Node *Node;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

typedef struct _Set *Set;
typedef Set PtrToSet;

struct _Node
{
    int u;
    Set s;
    PtrToElement next;
};

struct _Element
{
    int v;
    PtrToElement next;
};

struct _Set
{
    Node x;
    int rank;
    PtrToSet parent;
};

Graph New_Graph(int n);
void Make_Set(Node x);
void Union(Node x, Node y);
void Link(Node x, Node y);
Set Find_Set(Node x);

int main()
{
    int n = 0, m = 0, p = 0;
    scanf("%d %d %d", &n, &m, &p);

    Graph G = New_Graph(n);

    for (int i = 1; i <= n; i++)
    {
        Make_Set(G[i]);
    }

    for (int i = 0; i < m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        Union(G[a], G[b]);
    }

    for (int i = 0; i < p; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        if (Find_Set(G[a]) == Find_Set(G[b]))
        {
            printf("Yes\n");
        }
        else
        {
            printf("No\n");
        }
    }
}

Graph New_Graph(int n)
{
    Graph G = (Graph)malloc((n + 1) * sizeof(Node));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (Node)malloc(sizeof(struct _Node));
        G[i]->u = i;
        G[i]->next = NULL;
    }

    return G;
}

void Make_Set(Node x)
{
    Set s = (Set)malloc(sizeof(struct _Set));
    s->x = x;
    s->rank = 0;
    s->parent = s;

    x->s = s;
}

void Union(Node x, Node y)
{
    Link(Find_Set(x)->x, Find_Set(y)->x);
}

void Link(Node x, Node y)
{
    if (x->s->rank > y->s->rank)
    {
        y->s->parent = x->s;
    }
    else
    {
        x->s->parent = y->s;

        if (x->s->rank == y->s->rank)
        {
            y->s->rank++;
        }
    }
}

Set Find_Set(Node x)
{
    if (x->s->parent != x->s)
    {
        x->s->parent = Find_Set(x->s->parent->x);
    }

    return x->s->parent;
}