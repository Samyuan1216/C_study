#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct _Node *Node;
typedef Node PtrToNode;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

typedef struct _Queue *Queue;

typedef enum
{
    White, Gray, Black
} Color;

struct _Node
{
    int u;
    int d;
    Color color;
    PtrToNode parent;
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

struct _Queue
{
    Node *A;
    int length;
    int head;
    int tail;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
void Edmonds_Karp(Graph G, Node s, Node t, int n);
bool BFS_Exist(Graph G, Node s, Node t, int n);
void Create_Gf(Graph G, int n);
void Delete_Gf(Graph G, int n);
int Min_f(Node t);
Element Search_Edge(Node x, Node y);
Queue New_Queue(Graph G, int n);
void Enqueue(Queue Q, Node x);
Node Dequeue(Queue Q);
void Print_Flow(Graph G, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    Edmonds_Karp(G, G[1], G[n], n);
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

void Edmonds_Karp(Graph G, Node s, Node t, int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (Element v = G[i]->next; v != NULL; v = v->next)
        {
            v->f = 0;
        }

        G[i]->next_f = NULL;
    }

    while (BFS_Exist(G, s, t, n) == true)
    {
        int cf = Min_f(t);

        Node x = t, y = t->parent;
        while (y != NULL)
        {
            Element tf = Search_Edge(y, x);

            if (tf != NULL)
            {
                tf->f += cf;
            }
            else
            {
                tf = Search_Edge(x, y);

                tf->f -= cf;
            }

            x = y;
            y = x->parent;
        }
    }
}

bool BFS_Exist(Graph G, Node s, Node t, int n)
{
    Create_Gf(G, n);

    for (int i = 1; i <= n; i++)
    {
        G[i]->d = 0x7fffffff;
        G[i]->parent = NULL;
        G[i]->color = White;
    }

    s->d = 0;
    s->parent = NULL;
    s->color = Gray;

    Queue Q = New_Queue(G, n);
    Enqueue(Q, s);

    while (Q->head != Q->tail)
    {
        Node u = Dequeue(Q);

        for (Element v = u->next_f; v != NULL; v = v->next)
        {
            if (G[v->v]->color == White)
            {
                G[v->v]->d = u->d + 1;
                G[v->v]->color = Gray;
                G[v->v]->parent = u;
                
                Enqueue(Q, G[v->v]);
            }
        }

        u->color = Black;
    }

    Delete_Gf(G, n);

    if (t->parent != NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void Create_Gf(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (Element v = G[i]->next; v != NULL; v = v->next)
        {
            if (v->c - v->f > 0)
            {
                Element t = (Element)malloc(sizeof(struct _Element));
                t->v = v->v;
                t->f = v->c - v->f;
                t->next = G[i]->next_f;
                G[i]->next_f = t;
            }

            if (v->f > 0)
            {
                Element t = (Element)malloc(sizeof(struct _Element));
                t->v = i;
                t->f = v->f;
                t->next = G[v->v]->next_f;
                G[v->v]->next_f = t;
            }
        }
    }
}

void Delete_Gf(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        Element v = G[i]->next_f;
        while (v != NULL)
        {
            Element t = v;
            v = v->next;
            free(t);
        }

        G[i]->next_f = NULL;
    }
}

int Min_f(Node t)
{
    int min = 0x7fffffff;
    Node x = t, y = t->parent;
    while (y != NULL)
    {
        Element tf = Search_Edge(y, x);

        if (tf != NULL)
        {
            min = (tf->c - tf->f) < min? (tf->c - tf->f): min;
        }
        else
        {
            tf = Search_Edge(x, y);

            min = tf->f < min? tf->f: min;
        }

        x = y;
        y = x->parent;
    }

    return min;
}

Element Search_Edge(Node x, Node y)
{
    Element tf = NULL;
    for (Element v = x->next; v != NULL; v = v->next)
    {
        if (v->v == y->u)
        {
            tf = v;
            break;
        }
    }

    return tf;
}

Queue New_Queue(Graph G, int n)
{
    Queue Q = (Queue)malloc(sizeof(struct _Queue));
    Q->length = n;
    Q->head = 0;
    Q->tail = 0;
    Q->A = (Node*)malloc(Q->length * sizeof(Node));

    return Q;
}

void Enqueue(Queue Q, Node x)
{
    Q->A[Q->tail] = x;
    Q->tail++;

    if (Q->tail == Q->length)
    {
        Q->tail = 0;
    }
}

Node Dequeue(Queue Q)
{
    Node t = Q->A[Q->head];
    Q->head++;

    if (Q->head == Q->length)
    {
        Q->head = 0;
    }

    return t;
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