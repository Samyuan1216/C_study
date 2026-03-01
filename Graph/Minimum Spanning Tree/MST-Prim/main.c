#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct _Element *PtrToElement;
struct _Element
{
    int v;
    int w;
    PtrToElement next;
};
typedef PtrToElement Element;

typedef struct _Node *PtrToNode;
struct _Node
{
    int v;
    int key;
    int status;
    PtrToNode parent;
    PtrToElement next;
};
typedef PtrToNode Node;
typedef Node *Graph;

struct _Heap
{
    Node *A;
    int length;
    int Heap_size;
};
typedef struct _Heap *Heap;

Graph New_Graph(int n);
void Add(Graph G, int m);
void MST_Prim(Graph G, Node r, int n);
Heap New_Heap(Graph G, int n);
void Build_Min_Heap(Heap Q);
void Min_Heapify(Heap Q, int i);
void Heap_Increase_Key(Heap Q, Node uv, int k);
int Parent(int i);
int Left(int i);
int Right(int i);
Node Heap_Extract_Min(Heap Q);
void Print_Spanning_Tree(Graph G, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add(G, m);

    MST_Prim(G, G[1], n);

    Print_Spanning_Tree(G, n);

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

void Add(Graph G, int m)
{
    for (int i = 1; i <= m; i++)
    {
        int a = 0, b = 0, w = 0;
        scanf("%d %d %d", &a, &b, &w);

        Element t1 = (Element)malloc(sizeof(struct _Element));
        t1->v = b;
        t1->w = w;
        t1->next = G[a]->next;
        G[a]->next = t1;

        Element t2 = (Element)malloc(sizeof(struct _Element));
        t2->v = a;
        t2->w = w;
        t2->next = G[b]->next;
        G[b]->next = t2;
    }
}

void MST_Prim(Graph G, Node r, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->key = INT_MAX;
        G[i]->status = 0;
        G[i]->parent = NULL;
    }

    r->key = 0;
    Heap Q = New_Heap(G, n);

    while (Q->Heap_size >= 0)
    {
        Node u = Heap_Extract_Min(Q);

        for (Element v = u->next; v != NULL; v = v->next)
        {
            if (G[v->v]->status == 1 && v->w < G[v->v]->key)
            {
                Heap_Increase_Key(Q, G[v->v], v->w);
                G[v->v]->parent = u;
            }
        }
    }
}

Heap New_Heap(Graph G, int n)
{
    Heap Q = (Heap)malloc(sizeof(struct _Heap));
    Q->length = n;
    Q->Heap_size = n - 1;

    Q->A = (Node*)malloc(Q->length * sizeof(Node));
    for (int i = 0; i < Q->length; i++)
    {
        Q->A[i] = G[i + 1];
        G[i + 1]->status = 1;
    }

    Build_Min_Heap(Q);

    return Q;
}

void Build_Min_Heap(Heap Q)
{
    for (int i = (Q->Heap_size - 1) / 2; i >= 0; i--)
    {
        Min_Heapify(Q, i);
    }
}

void Min_Heapify(Heap Q, int i)
{
    int l = Left(i), r = Right(i), min = INT_MAX;

    if (l <= Q->Heap_size && Q->A[i]->key > Q->A[l]->key)
    {
        min = l;
    }
    else
    {
        min = i;
    }

    if (r <= Q->Heap_size && Q->A[min]->key > Q->A[r]->key)
    {
        min = r;
    }

    if (min != i)
    {
        Node t = Q->A[i];
        Q->A[i] = Q->A[min];
        Q->A[min] = t;

        Min_Heapify(Q, min);
    }
}

void Heap_Increase_Key(Heap Q, Node uv, int k)
{
    int i = 0;
    for (i; i <= Q->Heap_size; i++)
    {
        if (Q->A[i] == uv)
        {
            Q->A[i]->key = k;
            break;
        }
    }

    for (i; i > 0 && Q->A[i] < Q->A[Parent(i)]; i = Parent(i))
    {
        Node t = Q->A[i];
        Q->A[i] = Q->A[Parent(i)];
        Q->A[Parent(i)] = t;
    }
}

int Parent(int i)
{
    return (i - 1) / 2;
}

int Left(int i)
{
    return i * 2 + 1;
}

int Right(int i)
{
    return (i + 1) * 2;
}

Node Heap_Extract_Min(Heap Q)
{
    Node min = Q->A[0];
    min->status = 0;
    
    Q->A[0] = Q->A[Q->Heap_size];
    Q->Heap_size--;

    Min_Heapify(Q, 0);

    return min;
}

void Print_Spanning_Tree(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        if (G[i]->parent != NULL)
        {
            printf("[%d -> %d: %d]", G[i]->parent->v, G[i]->v, G[i]->key);
        }
    }
}

/*
9 14
1 2 4
1 8 8
2 3 8
2 8 11
3 4 7
3 6 4
3 9 2
4 5 9
4 6 14
5 6 10
6 7 2
7 8 1
7 9 6
8 9 7
*/