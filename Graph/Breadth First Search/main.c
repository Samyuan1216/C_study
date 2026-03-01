#include <stdio.h>
#include <stdlib.h>

typedef struct _Node *Node;
typedef Node PtrToNode;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

typedef struct _Queue *Queue;

enum ColorType
{
    White, Gray, Black
};
typedef enum ColorType Color;

struct _Node
{
    int u;
    int d;
    Color color;
    PtrToElement next;
    PtrToNode parent;
};

struct _Element
{
    int v;
    PtrToElement next;
};

struct _Queue
{
    int *A;
    int head;
    int tail;
    int length;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
void BFS(Graph G, Node r, int n);
Queue New_Queue(int n);
void Enqueue(Queue Q, int x);
int Dequeue(Queue Q);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    BFS(G, G[1], n);

    for (int i = 1; i <= n; i++)
    {
        if (G[i]->color == Black)
        {
            printf("[%d: %d] ", G[i]->u, G[i]->d);
        }
    }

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
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        Element t1 = (Element)malloc(sizeof(struct _Element));
        t1->v = b;
        t1->next = G[a]->next;
        G[a]->next = t1;

        Element t2 = (Element)malloc(sizeof(struct _Element));
        t2->v = a;
        t2->next = G[b]->next;
        G[b]->next = t2;
    }
}

void BFS(Graph G, Node r, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->color = White;
        G[i]->d = 0;
        G[i]->parent = NULL;
    }

    r->d = 0;
    r->color = Gray;
    r->parent = NULL;

    Queue Q = New_Queue(n);
    Enqueue(Q, r->u);

    while (Q->head != Q->tail)
    {
        Node u = G[Dequeue(Q)];

        for (Element v = u->next; v != NULL; v = v->next)
        {
            if (G[v->v]->color == White)
            {
                G[v->v]->color = Gray;
                G[v->v]->d = u->d + 1;
                G[v->v]->parent = u;
                Enqueue(Q, G[v->v]->u);
            }
        }

        u->color = Black;
    }
}

Queue New_Queue(int n)
{
    Queue Q = (Queue)malloc(sizeof(struct _Queue));
    Q->head = 0;
    Q->tail = 0;
    Q->length = n;
    Q->A = (int*)malloc(Q->length * sizeof(int));

    return Q;
}

void Enqueue(Queue Q, int x)
{
    Q->A[Q->tail] = x;
    Q->tail++;

    if (Q->tail == Q->length)
    {
        Q->tail = 0;
    }
}

int Dequeue(Queue Q)
{
    int t = Q->A[Q->head];
    Q->head++;

    if (Q->head == Q->length)
    {
        Q->head = 0;
    }

    return t;
}

/*
8 10
1 2
1 4
2 3
4 5
4 6
5 6
5 7
6 7
6 8
7 8
*/