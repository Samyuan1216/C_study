#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct _Node *Node;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

struct _Node
{
    int u;
    int e;
    int h;
    PtrToElement next;
    PtrToElement next_f;
};

struct _Element
{
    int v;
    int c;
    int f;
    PtrToElement next;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
void Generic_Push_Relabel(Graph G, int n);
void Initialize_Prelabel(Graph G, Node s, int n);
Node Overflow(Graph G, int n);
bool Is_Push(Graph G, Node u);
Node Find_Push(Graph G, Node u);
void Push(Node u, Node v);
int Search_Edge_f(Node u, Node v);
bool Search_Edge(Node u, Node v);
bool Is_Relabel(Graph G, Node u);
void Relabel(Graph G, Node u);
int min_h(Graph G, Node u);
int min(int a, int b);
void Print_Flow(Graph G, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    Generic_Push_Relabel(G, n);
    Print_Flow(G, n);

    return 0;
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

void Add_Edge(Graph G, int m)
{
    for (int i = 1; i <= m; i++)
    {
        int a = 0, b = 0, c = 0;
        scanf("%d %d %d", &a, &b, &c);

        Element t = (Element)malloc(sizeof(struct _Element));
        t->v = b;
        t->c = c;
        t->next = G[a]->next;
        G[a]->next = t;
    }
}

void Generic_Push_Relabel(Graph G, int n)
{
    Initialize_Prelabel(G, G[1], n);

    for (Node u = Overflow(G, n); u != NULL; u = Overflow(G, n))
    {
        if (Is_Push(G, u) == true)
        {
            Node v = Find_Push(G, u);
            Push(u, v);
        }
        else if (Is_Relabel(G, u) == true)
        {
            Relabel(G, u);
        }
    }
}

void Initialize_Prelabel(Graph G, Node s, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->e = 0;
        G[i]->h = 0;
        G[i]->next_f = NULL;

        for (Element v = G[i]->next; v != NULL; v = v->next)
        {
            v->f = 0;
        }
    }

    s->h = n;

    for (Element v = s->next; v != NULL; v = v->next)
    {
        v->f = v->c;
        G[v->v]->e = v->c;
        s->e -= v->c;

        Element t_f = (Element)malloc(sizeof(struct _Element));
        t_f->v = s->u;
        t_f->f = v->f;
        t_f->next = G[v->v]->next_f;
        G[v->v]->next_f = t_f;
    }

    for (int i = 2; i <= n; i++)
    {
        for (Element v = G[i]->next; v != NULL; v = v->next)
        {
            Element t_f = (Element)malloc(sizeof(struct _Element));
            t_f->v = v->v;
            t_f->f = v->c;
            t_f->next = G[i]->next_f;
            G[i]->next_f = t_f;
        }
    }
}

Node Overflow(Graph G, int n)
{
    Node u = NULL;
    for (int i = 1; i < n; i++)
    {
        if (G[i]->e > 0)
        {
            u = G[i];
            break;
        }
    }

    return u;
}

bool Is_Push(Graph G, Node u)
{
    for (Element v = u->next_f; v != NULL; v = v->next)
    {
        if (u->h == G[v->v]->h + 1)
        {
            return true;
        }
    }

    return false;
}

Node Find_Push(Graph G, Node u)
{
    for (Element v = u->next_f; v != NULL; v = v->next)
    {
        if (u->h == G[v->v]->h + 1)
        {
            return G[v->v];
        }
    }

    return NULL;
}

void Push(Node u, Node v)
{
    int delta_f = min(u->e, Search_Edge_f(u, v));

    if (Search_Edge(u, v) == true)
    {
        for (Element t = u->next; t != NULL; t = t->next)
        {
            if (t->v == v->u)
            {
                if (t->f == 0)
                {
                    Element t_f = (Element)malloc(sizeof(struct _Element));
                    t_f->v = u->u;
                    t_f->f = 0;
                    t_f->next = v->next_f;
                    v->next_f = t_f;
                }

                t->f += delta_f;
                break;
            }
        }

        for (Element t = u->next_f, p = NULL; t != NULL; p = t, t = t->next)
        {
            if (t->v == v->u)
            {
                t->f -= delta_f;

                if (t->f == 0 && p == NULL)
                {
                    u->next_f = t->next;
                }
                else if (t->f == 0 && p != NULL)
                {
                    p->next = t->next;
                }

                break;
            }
        }

        for (Element t = v->next_f; t != NULL; t = t->next)
        {
            if (t->v == u->u)
            {
                t->f += delta_f;
                break;
            }
        }
    }
    else
    {
        for (Element t = v->next; t != NULL; t = t->next)
        {
            if (t->v == u->u)
            {
                if (t->f == t->c)
                {
                    Element t_f = (Element)malloc(sizeof(struct _Element));
                    t_f->v = u->u;
                    t_f->f = 0;
                    t_f->next = v->next_f;
                    v->next_f = t_f;
                }

                t->f -= delta_f;
                break;
            }
        }

        for (Element t = u->next_f, p = NULL; t != NULL; p = t, t = t->next)
        {
            if (t->v == v->u)
            {
                t->f -= delta_f;

                if (t->f == 0 && p == NULL)
                {
                    u->next_f = t->next;
                }
                else if (t->f == 0 && p != NULL)
                {
                    p->next = t->next;
                }

                break;
            }
        }

        for (Element t = v->next_f; t != NULL; t = t->next)
        {
            if (t->v == u->u)
            {
                t->f += delta_f;
                break;
            }
        }
    }

    u->e -= delta_f;
    v->e += delta_f;
}

int Search_Edge_f(Node u, Node v)
{
    for (Element t = u->next_f; t != NULL; t = t->next)
    {
        if (t->v == v->u)
        {
            return t->f;
        }
    }

    return 0;
}

bool Search_Edge(Node u, Node v)
{
    for (Element t = u->next; t != NULL; t = t->next)
    {
        if (t->v == v->u)
        {
            return true;
        }
    }

    return false;
}

bool Is_Relabel(Graph G, Node u)
{
    for (Element v = u->next_f; v != NULL; v = v->next)
    {
        if (u->h > G[v->v]->h)
        {
            return false;
        }
    }

    return true;
}

void Relabel(Graph G, Node u)
{
    u->h = 1 + min_h(G, u);
}

int min_h(Graph G, Node u)
{
    int min_h = 0x7fffffff;
    for (Element v = u->next_f; v != NULL; v = v->next)
    {
        if (min_h > G[v->v]->h)
        {
            min_h = G[v->v]->h;
        }
    }

    return min_h;
}

int min(int a, int b)
{
    return a < b? a: b;
}

void Print_Flow(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (Element v = G[i]->next; v != NULL; v = v->next)
        {
            printf("[%d -> %d: %d] ", G[i]->u, G[v->v]->u, v->f);
        }

        printf("\n");
    }
}

/*
6 9
1 2 16
1 3 13
2 4 12
3 2 4
3 5 14
4 3 9
4 6 20
5 4 7
5 6 4
*/