// Prim
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct _Node *Node;
typedef Node PtrToNode;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

typedef struct _Heap *Heap;

struct _Node
{
    int u;
    int key;
    int status;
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
    Graph A;
    int heap_size;
    int length;
};

Graph New_Graph(int N);
void Add_Edge(Graph G, int M);
void MST_Prim(Graph G, Node r, int N, int M);
Heap New_Heap(Graph G, int N);
void Build_Min_Heap(Heap H);
void Min_Heapify(Heap H, int i);
int Left(int i);
int Right(int i);
int Parent(int i);
Node Heap_Extract_Min(Heap H);
void Heap_Increase_Key(Heap H, Node x, int key);

int main()
{
    int N = 0, M = 0;
    scanf("%d %d", &N, &M);

    Graph G = New_Graph(N);
    Add_Edge(G, M);

    MST_Prim(G, G[1], N, M);

    return 0;
}

Graph New_Graph(int N)
{
    Graph G = (Graph)malloc((N + 1) * sizeof(Node));
    for (int i = 1; i <= N; i++)
    {
        G[i] = (Node)malloc(sizeof(struct _Node));
        G[i]->u = i;
        G[i]->next = NULL;
    }

    return G;
}

void Add_Edge(Graph G, int M)
{
    for (int i = 1; i <= M; i++)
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

void MST_Prim(Graph G, Node r, int N, int M)
{
    for (int i = 1; i <= N; i++)
    {
        G[i]->key = INT_MAX;
        G[i]->parent = NULL;
        G[i]->status = 0;
    }

    r->key = 0;

    Heap H = New_Heap(G, N);
    while (H->heap_size >= 0)
    {
        Node u = Heap_Extract_Min(H);
        for (Element v = u->next; v != NULL; v = v->next)
        {
            if (G[v->v]->status == 1 && v->w < G[v->v]->key)
            {
                G[v->v]->parent = u;
                Heap_Increase_Key(H, G[v->v], v->w);
            }
        }
    }

    int index = 0, t = 0;
    for (int i = 1; i <= N; i++)
    {
        if (G[i]->parent != NULL)
        {
            index += G[i]->key;
            t++;
        }
    }

    if (t == N - 1)
    {
        printf("%d\n", index);
    }
    else
    {
        printf("orz\n");
    }
}

Heap New_Heap(Graph G, int N)
{
    Heap H = (Heap)malloc(sizeof(struct _Heap));
    H->length = N;

    H->A = (Graph)malloc(N * sizeof(Node));
    for (int i = 0; i < N; i++)
    {
        H->A[i] = G[i + 1];
        G[i + 1]->status = 1;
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

    if (l <= H->heap_size && H->A[l]->key < H->A[i]->key)
    {
        min = l;
    }
    else
    {
        min = i;
    }

    if (r <= H->heap_size && H->A[r]->key < H->A[min]->key)
    {
        min = r;
    }

    if (min != i)
    {
        Node t = H->A[i];
        H->A[i] = H->A[min];
        H->A[min] = t;

        Min_Heapify(H, min);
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

Node Heap_Extract_Min(Heap H)
{
    Node min = H->A[0];
    min->status = 0;

    H->A[0] = H->A[H->heap_size];
    H->heap_size--;

    Min_Heapify(H, 0);

    return min;
}

void Heap_Increase_Key(Heap H, Node x, int key)
{
    int i = 0;
    for (i; i <= H->heap_size; i++)
    {
        if (H->A[i] == x)
        {
            H->A[i]->key = key;
            break;
        }
    }

    for (i; i > 0 && H->A[i]->key < H->A[Parent(i)]->key; i = Parent(i))
    {
        Node t = H->A[i];
        H->A[i] = H->A[Parent(i)];
        H->A[Parent(i)] = t;
    }
}

// Kruskal
// #include <stdio.h>
// #include <stdlib.h>

// typedef struct _Node *Node;
// typedef Node *Graph;

// typedef struct _Element *Element;
// typedef Element PtrToElement;

// typedef struct _Set *Set;
// typedef Set PtrToSet;

// typedef struct _Edge *Edge;

// typedef struct _Heap *Heap;

// struct _Node
// {
//     int u;
//     Set s;
//     PtrToElement next;
// };

// struct _Element
// {
//     int v;
//     int w;
//     PtrToElement next;
// };

// struct _Set
// {
//     Node x;
//     int rank;
//     PtrToSet parent;
// };

// struct _Edge
// {
//     Node u;
//     Node v;
//     int w;
// };

// struct _Heap
// {
//     Edge *E;
//     int heap_size;
//     int length;
// };

// Graph New_Graph(int N);
// void Add_Edge(Graph G, Edge *E, int M);
// void MST_Kurskal(Graph G, Edge *E, int N, int M);
// Edge *New_Edge(Graph G, int M);
// void Sort(Edge *E, int M);
// void Build_Max_Heap(Heap H);
// void Max_Heapify(Heap H, int i);
// int Left(int i);
// int Right(int i);
// void Make_Set(Node x);
// void Union(Node x, Node y);
// void Link(Node x, Node y);
// Set Find_Set(Node x);

// int main()
// {
//     int N = 0, M = 0;
//     scanf("%d %d", &N, &M);

//     Graph G = New_Graph(N);
//     Edge *E = New_Edge(G, M);
//     Add_Edge(G, E, M);

//     MST_Kurskal(G, E, N, M);

//     return 0;
// }

// Graph New_Graph(int N)
// {
//     Graph G = (Graph)malloc((N + 1) * sizeof(Node));
//     for (int i = 1; i <= N; i++)
//     {
//         G[i] = (Node)malloc(sizeof(struct _Node));
//         G[i]->u = i;
//         G[i]->next = NULL;
//     }

//     return G;
// }

// void Add_Edge(Graph G, Edge *E, int M)
// {
//     for (int i = 1; i <= M; i++)
//     {
//         int a = 0, b = 0, w = 0;
//         scanf("%d %d %d", &a, &b, &w);

//         Edge t_e = (Edge)malloc(sizeof(struct _Edge));
//         t_e->u = G[a];
//         t_e->v = G[b];
//         t_e->w = w;
//         E[i - 1] = t_e;

//         Element t1 = (Element)malloc(sizeof(struct _Element));
//         t1->v = b;
//         t1->w = w;
//         t1->next = G[a]->next;
//         G[a]->next = t1;

//         Element t2 = (Element)malloc(sizeof(struct _Element));
//         t2->v = a;
//         t2->w = w;
//         t2->next = G[b]->next;
//         G[b]->next = t2;
//     }
// }

// void MST_Kurskal(Graph G, Edge *E, int N, int M)
// {
//     for (int i = 1; i <= N; i++)
//     {
//         Make_Set(G[i]);
//     }

//     Sort(E, M);

//     int index = 0, t = 0;
//     for (int i = 0; i < M; i++)
//     {
//         if (Find_Set(E[i]->u) != Find_Set(E[i]->v))
//         {
//             Union(E[i]->u, E[i]->v);
//             index += E[i]->w;
//             t++;
//         }
//     }

//     if (t == N - 1)
//     {
//         printf("%d\n", index);
//     }
//     else
//     {
//         printf("orz\n");
//     }
// }

// Edge *New_Edge(Graph G, int M)
// {
//     Edge *E = (Edge*)malloc(M * sizeof(Edge));
//     for (int i = 0; i < M; i++)
//     {
//         E[i] = NULL;
//     }

//     return E;
// }

// void Sort(Edge *E, int M)
// {
//     Heap H = (Heap)malloc(sizeof(struct _Heap));
//     H->E = E;
//     H->length = M;

//     Build_Max_Heap(H);

//     for (H->heap_size; H->heap_size > 0; )
//     {
//         Edge t = H->E[H->heap_size];
//         H->E[H->heap_size] = H->E[0];
//         H->E[0] = t;

//         H->heap_size--;
//         Max_Heapify(H, 0);
//     }
// }

// void Build_Max_Heap(Heap H)
// {
//     H->heap_size = H->length - 1;
//     for (int i = (H->heap_size - 1) / 2; i >= 0; i--)
//     {
//         Max_Heapify(H, i);
//     }
// }

// void Max_Heapify(Heap H, int i)
// {
//     int l = Left(i), r = Right(i), max = 0;

//     if (l <= H->heap_size && H->E[l]->w > H->E[i]->w)
//     {
//         max = l;
//     }
//     else
//     {
//         max = i;
//     }

//     if (r <= H->heap_size && H->E[r]->w > H->E[max]->w)
//     {
//         max = r;
//     }

//     if (max != i)
//     {
//         Edge t = H->E[max];
//         H->E[max] = H->E[i];
//         H->E[i] = t;

//         Max_Heapify(H, max);
//     }
// }

// int Left(int i)
// {
//     return i * 2 + 1;
// }

// int Right(int i)
// {
//     return (i + 1) * 2;
// }

// void Make_Set(Node x)
// {
//     Set s = (Set)malloc(sizeof(struct _Set));
//     s->x = x;
//     s->rank = 0;
//     s->parent = s;

//     x->s = s;
// }

// void Union(Node x, Node y)
// {
//     Link(Find_Set(x)->x, Find_Set(y)->x);
// }

// void Link(Node x, Node y)
// {
//     if (x->s->rank > y->s->rank)
//     {
//         y->s->parent = x->s;
//     }
//     else
//     {
//         x->s->parent = y->s;

//         if (x->s->rank == y->s->rank)
//         {
//             y->s->rank++;
//         }
//     }
// }

// Set Find_Set(Node x)
// {
//     if (x->s->parent != x->s)
//     {
//         x->s->parent = Find_Set(x->s->parent->x);
//     }

//     return x->s->parent;
// }