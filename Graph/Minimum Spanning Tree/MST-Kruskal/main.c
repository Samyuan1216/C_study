#include <stdio.h>
#include <stdlib.h>

typedef struct _Element *PtrToElement;
typedef struct _Set *PtrToSet;

typedef struct _Node *Node;
typedef Node *Graph;
typedef PtrToElement Element;
typedef PtrToSet Set;
typedef struct _Edge *Edge;

struct _Edge
{
    Node u;
    Node v;
    int w;
};

struct _Node
{
    int v;
    Set s;
    PtrToElement next;
};

struct _Element
{
    int v;
    Edge E;
    PtrToElement next;
};

struct _Set
{
    Node k;
    int rank;
    PtrToSet p;
};

Graph New_Graph(int n);
Edge *New_Edge(int m);
void Add_Edge(Graph G, Edge *E, int m);
Edge *MST_Kruskal(Graph G, Edge *E, int n, int m);
void Make_Set(Node x);
void Union(Node x, Node y);
void Link(Node x, Node y);
Set Find_Set(Node x);
void sort(Edge *E, int m);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Edge *E = New_Edge(m);
    Add_Edge(G, E, m);

    Edge *A = MST_Kruskal(G, E, n, m);
    for (int i = 1; i <= m && A[i] != NULL; i++)
    {
        printf("[%d -> %d: %d] ", A[i]->u->v, A[i]->v->v, A[i]->w);
    }

    return 0;
}

Graph New_Graph(int n)
{
    Graph G = (Graph)malloc((n + 1) * sizeof(Node));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (Node)malloc(sizeof(struct _Node));
        G[i]->v = i;
        G[i]->next = NULL;
    }

    return G;
}

Edge *New_Edge(int m)
{
    Edge *E = (Edge*)malloc((m + 1) * sizeof(Edge));
    for (int i = 1; i <= m; i++)
    {
        E[i] = NULL;
    }

    return E;
}

void Add_Edge(Graph G, Edge *E, int m)
{
    for (int i = 1; i <= m; i++)
    {
        int a = 0, b = 0, w = 0;
        scanf("%d %d %d", &a, &b, &w);

        Edge t_e = (Edge)malloc(sizeof(struct _Edge));
        t_e->u = G[a];
        t_e->v = G[b];
        t_e->w = w;
        E[i] = t_e;

        Element t1 = (Element)malloc(sizeof(struct _Element));
        t1->E = t_e;
        t1->v = b;
        t1->next = G[a]->next;
        G[a]->next = t1;

        Element t2 = (Element)malloc(sizeof(struct _Element));
        t2->E = t_e;
        t2->v = a;
        t2->next = G[b]->next;
        G[b]->next = t2;
    }
}

Edge *MST_Kruskal(Graph G, Edge *E, int n, int m)
{
    Edge *A = New_Edge(m);

    for (int i = 1; i <= n; i++)
    {
        Make_Set(G[i]);
    }

    sort(E, m);

    int j = 1;
    for (int i = 1; i <= m; i++)
    {
        if (Find_Set(E[i]->u) != Find_Set(E[i]->v))
        {
            A[j] = E[i];
            j++;

            Union(E[i]->u, E[i]->v);
        }
    }

    return A;
}

void Make_Set(Node x)
{
    Set s = (Set)malloc(sizeof(struct _Set));
    s->k = x;
    s->rank = 0;
    s->p = s;

    x->s = s;
}

void Union(Node x, Node y)
{
    Link(Find_Set(x)->k, Find_Set(y)->k);
}

void Link(Node x, Node y)
{
    if (x->s->rank > y->s->rank)
    {
        y->s->p = x->s;
    }
    else
    {
        x->s->p = y->s;

        if (x->s->rank == y->s->rank)
        {
            y->s->rank++;
        }
    }
}

Set Find_Set(Node x)
{
    if (x->s != x->s->p)
    {
        x->s->p = Find_Set(x->s->p->k);
    }

    return x->s->p;
}

void sort(Edge *E, int m)
{
    for (int i = 2; i <= m; i++)
    {
        Edge t = E[i];
        int j = i - 1;
        for (j; j >= 1 && t->w < E[j]->w; j--)
        {
            E[j + 1] = E[j];
        }

        E[j + 1] = t;
    }
}