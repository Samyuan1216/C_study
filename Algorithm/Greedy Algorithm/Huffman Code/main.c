#include <stdio.h>
#include <stdlib.h>

typedef struct Data *PtrToNode;
struct Data
{
    int freq;
    PtrToNode left;
    PtrToNode right;
};
typedef PtrToNode Node;
typedef Node *Array;

struct Element
{
    Array H;
    int length;
    int heap_size;
};
typedef struct Element *Heap;

Heap Build_Min_Heap(int C[], int n);
void Min_Heapify(Heap Q, int i);
int Left(int i);
int Right(int i);
int Parent(int i);
Node Heap_Extract_Min(Heap Q);
void Heap_Insert(Heap Q, Node z);
Node Huffman(int C[], int n);

int main()
{
    int C[6] = {45, 13, 12, 16, 9, 5};
    int n = 6;

    Node N = Huffman(C, n);

    return 0;
}

Heap Build_Min_Heap(int C[], int n)
{
    Heap Q = (Heap)malloc(sizeof(struct Element));
    Q->length = n;
    Q->heap_size = Q->length - 1;
    Q->H = (Array)malloc(Q->length * sizeof(Node));

    for (int i = 0; i < Q->length; i++)
    {
        Node N = (Node)malloc(sizeof(struct Data));
        N->freq = C[i];
        N->left = NULL;
        N->right = NULL;

        Q->H[i] = N;
    }

    for (int i = (Q->heap_size - 1) / 2; i >= 0; i--)
    {
        Min_Heapify(Q, i);
    }

    return Q;
}

void Min_Heapify(Heap Q, int i)
{
    int l = Left(i), r = Right(i);
    int min = 0;

    if (l <= Q->heap_size && Q->H[l]->freq < Q->H[i]->freq)
    {
        min = l;
    }
    else
    {
        min = i;
    }

    if (r <= Q->heap_size && Q->H[r]->freq < Q->H[min]->freq)
    {
        min = r;
    }

    if (min != i)
    {
        Node t = Q->H[min];
        Q->H[min] = Q->H[i];
        Q->H[i] = t;

        Min_Heapify(Q, min);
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

Node Heap_Extract_Min(Heap Q)
{
    Node N = Q->H[0];
    Q->H[0] = Q->H[Q->heap_size];
    Q->heap_size--;

    Min_Heapify(Q, 0);

    return N;
}

void Heap_Insert(Heap Q, Node z)
{
    Q->heap_size++;
    Q->H[Q->heap_size] = z;

    for (int i = Q->heap_size; i > 0 && Q->H[i]->freq < Q->H[Parent(i)]->freq; i = Parent(i))
    {
        Node t = Q->H[Parent(i)];
        Q->H[Parent(i)] = Q->H[i];
        Q->H[i] = t;
    }
}

Node Huffman(int C[], int n)
{
    Heap Q = Build_Min_Heap(C, n);

    for (int i = 1; i <= n - 1; i++)
    {
        Node z = (Node)malloc(sizeof(struct Data));
        z->left = Heap_Extract_Min(Q);
        z->right = Heap_Extract_Min(Q);
        z->freq = z->left->freq + z->right->freq;

        Heap_Insert(Q, z);
    }

    return Heap_Extract_Min(Q);
}