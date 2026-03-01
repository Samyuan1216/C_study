#include <stdio.h>
#include <stdlib.h>

enum ColorType
{
    White, Gray, Black
};
typedef enum ColorType Color;

typedef struct Value *PtrToElement;
struct Value
{
    int v;
    PtrToElement next;
};
typedef PtrToElement Element;

struct Data
{
    int v;
    int d;
    int f;
    Color color;
    PtrToElement next;
};
typedef struct Data *Node;

struct Array
{
    int *s;
    int head;
    int tail;
    int length;
};
typedef struct Array *Queue;

Node *New_Graph(int n);
void Add(Node *G, int m);
void Strongly_Connected_Components(Node *G, int n);
void DFS(Node *G, int n);
void DFS_visit(Node *G, Node u, int *time);
Node *Graph_T(Node *G, int n);
void DFS_T(Node *G_T, int n);
void DFS_visit_T(Node *G_T, Queue Q, Node u);
Queue New_Queue(int n);
void Enqueue(Queue Q, int x);
int Dequeue(Queue Q);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Node *G = New_Graph(n);
    Add(G, m);

    Strongly_Connected_Components(G, n);

    return 0;
}

Node *New_Graph(int n)
{
    Node *G = (Node*)malloc((n + 1) * sizeof(Node));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (Node)malloc(sizeof(struct Data));
        G[i]->v = i;
        G[i]->next = NULL;
    }

    return G;
}

void Add(Node *G, int m)
{
    for (int i = 0; i < m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        Element t = (Element)malloc(sizeof(struct Value));
        t->v = b;
        t->next = G[a]->next;
        G[a]->next = t;
    }
}

void Strongly_Connected_Components(Node *G, int n)
{
    DFS(G, n);

    Node *G_T = Graph_T(G, n);

    DFS_T(G_T, n);
}

void DFS(Node *G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->color = White;
        G[i]->d = 0;
        G[i]->f = 0;
    }

    int *time = (int*)malloc(sizeof(int));
    *time = 0;

    for (int i = 1; i <= n; i++)
    {
        if (G[i]->color == White)
        {
            DFS_visit(G, G[i], time);
        }
    }
}

void DFS_visit(Node *G, Node u, int *time)
{
    (*time)++;
    u->d = *time;
    u->color = Gray;

    for (Element v = u->next; v != NULL; v = v->next)
    {
        if (G[v->v]->color == White)
        {
            DFS_visit(G, G[v->v], time);
        }
    }

    (*time)++;
    u->f = *time;
    u->color = Black;
}

Node *Graph_T(Node *G, int n)
{
    Node *G_T = (Node*)malloc((n + 1) * sizeof(Node));
    for (int i = 1; i <= n; i++)
    {
        G_T[i] = (Node)malloc(sizeof(struct Data));
        G_T[i]->next = NULL;
        G_T[i]->v = i;
        G_T[i]->f = G[i]->f;
    }

    for (int i = 1; i <= n; i++)
    {
        for (Element v = G[i]->next; v != NULL; v = v->next)
        {
            Element t = (Element)malloc(sizeof(struct Value));
            t->v = i;
            t->next = G_T[v->v]->next;
            G_T[v->v]->next = t;
        }
    }

    for (int i = 2; i <= n; i++)
    {
        int t = G_T[i]->f, j = i - 1;
        Node u = G_T[i];
        for (j; j >= 1 && t > G_T[j]->f; j--)
        {
            G_T[j + 1] = G_T[j];
        }

        G_T[j + 1] = u;
    }

    return G_T;
}

void DFS_T(Node *G_T, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G_T[i]->color = White;
    }

    for (int i = 1; i <= n; i++)
    {
        if (G_T[i]->color == White)
        {
            Queue Q = New_Queue(n);
            Enqueue(Q, i);
            DFS_visit_T(G_T, Q, G_T[i]);

            printf("[ ");
            while (Q->head != Q->tail)
            {
                int t = Dequeue(Q);
                printf("%d ", G_T[t]->v);
            }
            printf("]\n");
        }
    }
}

void DFS_visit_T(Node *G_T, Queue Q, Node u)
{
    u->color = Gray;

    for (Element v = u->next; v != NULL; v = v->next)
    {
        int i = 1;
        while (G_T[i]->v != v->v)
        {
            i++;
        }

        if (G_T[i]->color == White)
        {
            Enqueue(Q, i);
            DFS_visit_T(G_T, Q, G_T[i]);
        }
    }

    u->color = Black;
}

Queue New_Queue(int n)
{
    Queue Q = (Queue)malloc(sizeof(struct Array));
    Q->head = 0;
    Q->tail = 0;
    Q->length = n;
    
    Q->s = (int*)malloc(Q->length * sizeof(int));
    for (int i = 0; i < Q->length; i++)
    {
        Q->s[i] = 0;
    }

    return Q;
}

void Enqueue(Queue Q, int x)
{
    Q->s[Q->tail] = x;
    Q->tail++;

    if (Q->tail == Q->length)
    {
        Q->tail = 0;
    }
}

int Dequeue(Queue Q)
{
    int t = Q->s[Q->head];
    Q->head++;

    if (Q->head == Q->length)
    {
        Q->head = 0;
    }

    return t;
}