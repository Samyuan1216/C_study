#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct _Node *Node;
typedef Node *Graph;

typedef struct _Edge *Edge;
typedef Edge PtrToEdge;

typedef struct _Data *Data;
typedef Data PtrToData;

typedef struct _Neighbor *Neighbor;
typedef struct _List *List;

struct _Node
{
    int u;
    int e;
    int h;
    PtrToEdge next;
    PtrToEdge next_f;
    Neighbor N;
};

struct _Edge
{
    int v;
    int c;
    int f;
    PtrToEdge next;
};

struct _Data
{
    Node u;
    PtrToData next;
};

struct _Neighbor
{
    Data head;
    Data current;
};

struct _List
{
    Data head;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
void Relabel_To_Front(Graph G, Node s, Node t, int n);
void Initialize_Prelabel(Graph G, Node s, int n);
List New_List(Graph G, Node s, Node t, int n);
void New_Neighbor(Graph G, Node u, Node s, Node t, int n);
void Discharge(Graph G, Data u);
int Search_Edge_f(Node u, Node v);
void Push(Node u, Node v);
int min(int a, int b);
bool Search_Edge(Node u, Node v);
void Relabel(Graph G, Node u);
int min_h(Graph G, Node u);
void Print_Flow(Graph G, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    Relabel_To_Front(G, G[1], G[6], n);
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

        Edge e = (Edge)malloc(sizeof(struct _Edge));
        e->v = b;
        e->c = c;
        e->next = G[a]->next;
        G[a]->next = e;
    }
}

void Relabel_To_Front(Graph G, Node s, Node t, int n)
{
    Initialize_Prelabel(G, s, n);

    List L = New_List(G, s, t, n);

    for (int i = 1; i <= n; i++)
    {
        if (G[i] == s || G[i] == t)
        {
            continue;
        }

        New_Neighbor(G, G[i], s, t, n);
        G[i]->N->current = G[i]->N->head;
    }

    Data u = L->head;
    while (u != NULL)
    {
        int old_height = u->u->h;
        Discharge(G, u);

        if (u->u->h > old_height)
        {
            if (u != L->head)
            {
                Data v = L->head;
                while (v->next != u)
                {
                    v = v->next;
                }
                
                v->next = u->next;
                u->next = L->head;
                L->head = u;
            }
        }

        u = u->next;
    }
}

void Initialize_Prelabel(Graph G, Node s, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->e = 0;
        G[i]->h = 0;
        G[i]->next_f = NULL;

        for (Edge v = G[i]->next; v != NULL; v = v->next)
        {
            v->f = 0;
        }
    }

    s->h = n;

    for (Edge v = s->next; v != NULL; v = v->next)
    {
        v->f = v->c;
        G[v->v]->e = v->c;
        s->e -= v->c;

        Edge e = (Edge)malloc(sizeof(struct _Edge));
        e->f = v->c;
        e->v = s->u;
        e->next = G[v->v]->next_f;
        G[v->v]->next_f = e;
    }

    for (int i = 1; i <= n; i++)
    {
        if (G[i] == s)
        {
            continue;
        }

        for (Edge v = G[i]->next; v != NULL; v = v->next)
        {
            Edge e = (Edge)malloc(sizeof(struct _Edge));
            e->f = v->c;
            e->v = v->v;
            e->next = G[i]->next_f;
            G[i]->next_f = e;
        }
    }
}

List New_List(Graph G, Node s, Node t, int n)
{
    List L = (List)malloc(sizeof(struct _List));
    L->head = NULL;

    for (int i = 1; i <= n; i++)
    {
        if (G[i] == s || G[i] == t)
        {
            continue;
        }

        Data d = (Data)malloc(sizeof(struct _Data));
        d->u = G[i];
        d->next = L->head;
        L->head = d;
    }

    return L;
}

void New_Neighbor(Graph G, Node u, Node s, Node t, int n)
{
    u->N = (Neighbor)malloc(sizeof(struct _Neighbor));
    u->N->current = NULL;
    u->N->head = NULL;

    for (int i = 1; i <= n; i++)
    {
        for (Edge v = G[i]->next; v != NULL; v = v->next)
        {
            if (G[i] == u)
            {
                Data d = (Data)malloc(sizeof(struct _Data));
                d->u = G[v->v];
                d->next = u->N->head;
                u->N->head = d;
            }
            else if (v->v == u->u)
            {
                Data d = (Data)malloc(sizeof(struct _Data));
                d->u = G[i];
                d->next = u->N->head;
                u->N->head = d;
            }
        }
    }
}

void Discharge(Graph G, Data u)
{
    while (u->u->e > 0)
    {
        Data v = u->u->N->current;

        if (v == NULL)
        {
            Relabel(G, u->u);
            u->u->N->current = u->u->N->head;
        }
        else if (Search_Edge_f(u->u, v->u) > 0 && u->u->h == v->u->h + 1)
        {
            Push(u->u, v->u);
        }
        else
        {
            u->u->N->current = v->next;
        }
    }
}

int Search_Edge_f(Node u, Node v)
{
    for (Edge t = u->next_f; t != NULL; t = t->next)
    {
        if (t->v == v->u)
        {
            return t->f;
        }
    }

    return 0;
}

void Push(Node u, Node v)
{
    int delta_f = min(u->e, Search_Edge_f(u, v));

    if (Search_Edge(u, v) == true)
    {
        for (Edge e = u->next; e != NULL; e = e->next)
        {
            if (e->v == v->u)
            {
                if (e->f == 0)
                {
                    Edge e_f = (Edge)malloc(sizeof(struct _Edge));
                    e_f->v = u->u;
                    e_f->f = 0;
                    e_f->next = v->next_f;
                    v->next_f = e_f;
                }

                e->f += delta_f;
                break;
            }
        }

        for (Edge e = u->next_f, p = NULL; e != NULL; p = e, e = e->next)
        {
            if (e->v == v->u)
            {
                e->f -= delta_f;

                if (e->f == 0 && p == NULL)
                {
                    u->next_f = e->next;
                }
                else if (e->f == 0 && p != NULL)
                {
                    p->next = e->next;
                }

                break;
            }
        }

        for (Edge e = v->next_f; e != NULL; e = e->next)
        {
            if (e->v == u->u)
            {
                e->f += delta_f;
                break;
            }
        }
    }
    else
    {
        for (Edge e = v->next; e != NULL; e = e->next)
        {
            if (e->v == u->u)
            {
                if (e->f == e->c)
                {
                    Edge e_f = (Edge)malloc(sizeof(struct _Edge));
                    e_f->v = u->u;
                    e_f->f = 0;
                    e_f->next = v->next_f;
                    v->next_f = e_f;
                }

                e->f -= delta_f;
                break;
            }
        }

        for (Edge e = u->next_f, p = NULL; e != NULL; p = e, e = e->next)
        {
            if (e->v == v->u)
            {
                e->f -= delta_f;

                if (e->f == 0 && p == NULL)
                {
                    u->next_f = e->next;
                }
                else if (e->f == 0 && p != NULL)
                {
                    p->next = e->next;
                }

                break;
            }
        }

        for (Edge e = v->next_f; e != NULL; e = e->next)
        {
            if (e->v == u->u)
            {
                e->f += delta_f;
                break;
            }
        }
    }

    u->e -= delta_f;
    v->e += delta_f;
}

int min(int a, int b)
{
    return a < b? a: b;
}

bool Search_Edge(Node u, Node v)
{
    for (Edge e = u->next; e != NULL; e = e->next)
    {
        if (e->v == v->u)
        {
            return true;
        }
    }

    return false;
}

void Relabel(Graph G, Node u)
{
    u->h = 1 + min_h(G, u);
}

int min_h(Graph G, Node u)
{
    int min = 0x7ffffff;
    for (Edge e = u->next_f; e != NULL; e = e->next)
    {
        if (G[e->v]->h < min)
        {
            min = G[e->v]->h;
        }
    }

    return min;
}

void Print_Flow(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (Edge e = G[i]->next; e != NULL; e = e->next)
        {
            printf("[%d -> %d: %d] ", G[i]->u, G[e->v]->u, e->f);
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