#include <stdio.h>
#include <stdlib.h>

typedef struct _Node *Node;
typedef Node PtrToNode;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

typedef struct _Heap *Heap;

struct _Node
{
    int u;
    int d;
    PtrToElement next;
    PtrToNode parent;
};

struct _Element
{
    int v;
    int w;
    PtrToElement next;
};

struct _Heap
{
    Node *A;
    int *pos;
    int length;
    int heap_size;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
void Dijkstra(Graph G, Node s, int n);
void Initialize_Single_Source(Graph G, Node s, int n);
void Relax(Node u, Node v, int w);
Heap New_Heap(Graph G, int n);
void Build_Min_Heap(Heap H);
void Min_Heapify(Heap H, int i);
Node Heap_Extract_Min(Heap H);
void Heap_Increase_Key(Heap H, Node u, int key);
int Left(int i);
int Right(int i);
int Parent(int i);
void Print_Paths(Graph G, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    Dijkstra(G, G[1], n);
    Print_Paths(G, n);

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
        int a = 0, b = 0, w = 0;
        scanf("%d %d %d", &a, &b, &w);

        Element t = (Element)malloc(sizeof(struct _Element));
        t->v = b;
        t->w = w;
        t->next = G[a]->next;
        G[a]->next = t;
    }
}

void Dijkstra(Graph G, Node s, int n)
{
    Initialize_Single_Source(G, s, n);

    Heap H = New_Heap(G, n);

    while (H->heap_size >= 0 && H->A[0]->d < 0x7fffffff)
    {
        Node u = Heap_Extract_Min(H);
        for (Element v = u->next; v != NULL; v = v->next)
        {
            int t = G[v->v]->d;
            Relax(u, G[v->v], v->w);

            if (G[v->v]->d != t)
            {
                Heap_Increase_Key(H, G[v->v], G[v->v]->d);
            }
        }
    }
}

void Initialize_Single_Source(Graph G, Node s, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->d = 0x7fffffff;
        G[i]->parent = NULL;
    }

    s->d = 0;
}

void Relax(Node u, Node v, int w)
{
    if (v->d > u->d + w)
    {
        v->d = u->d + w;
        v->parent = u;
    }
}

Heap New_Heap(Graph G, int n)
{
    Heap H = (Heap)malloc(sizeof(struct _Heap));
    H->length = n;

    H->A = (Node*)malloc(H->length * sizeof(Node));
    H->pos = (int*)malloc((H->length + 1) * sizeof(int));
    for (int i = 0; i < H->length; i++)
    {
        H->A[i] = G[i + 1];
        H->pos[G[i + 1]->u] = i;
    }

    Build_Min_Heap(H);

    return H;
}

void Build_Min_Heap(Heap H)
{
    H->heap_size = H->length - 1;
    for (int i = (H->heap_size - 1) / 2; i >= 0; i--)
    {
        Min_Heapify(H, i);
    }
}

void Min_Heapify(Heap H, int i)
{
    int l = Left(i), r = Right(i), min = 0;

    if (l <= H->heap_size && H->A[l]->d < H->A[i]->d)
    {
        min = l;
    }
    else
    {
        min = i;
    }

    if (r <= H->heap_size && H->A[r]->d < H->A[min]->d)
    {
        min = r;
    }

    if (min != i)
    {
        Node temp = H->A[min];
        H->A[min] = H->A[i];
        H->A[i] = temp;

        H->pos[H->A[min]->u] = min;
        H->pos[H->A[i]->u] = i;

        Min_Heapify(H, min);
    }
}

Node Heap_Extract_Min(Heap H)
{
    Node t = H->A[0];
    H->A[0] = H->A[H->heap_size];
    H->pos[H->A[H->heap_size]->u] = 0;
    H->heap_size--;

    Min_Heapify(H, 0);

    return t;
}

void Heap_Increase_Key(Heap H, Node u, int key)
{
    for (int i = H->pos[u->u]; i > 0 && H->A[i]->d < H->A[Parent(i)]->d; i = Parent(i))
    {
        Node temp = H->A[Parent(i)];
        H->A[Parent(i)] = H->A[i];
        H->A[i] = temp;

        H->pos[H->A[Parent(i)]->u] = Parent(i);
        H->pos[H->A[i]->u] = i;
    }
}

int Left(int i)
{
    return i * 2 + 1;
}

int Right(int i)
{
    return (i + 1) * 2;
}

int Parent(int i)
{
    return (i - 1) / 2;
}

void Print_Paths(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        Node u = G[i];
        while (u != NULL)
        {
            printf("[%d: %d] ", u->u, u->d);

            u = u->parent;
        }

        printf("\n");
    }
}

/*
5 10
1 2 5
1 3 10
2 3 3
2 4 2
2 5 9
3 2 2
3 5 1
4 1 7
4 5 6
5 4 4
*/