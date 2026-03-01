#include <stdio.h>
#include <stdlib.h>

struct Data
{
    int A[100];
    int length;
    int heap_size;
};
typedef struct Data *Heap;

void Scan_array(Heap A);
void Build_Max_Heap(Heap A);
void Max_Heapify(Heap A, int i);
int Parent(int i);
int Left(int i);
int Right(int i);
int Heap_Maximum(Heap A);
int Heap_Extract_Max(Heap A);
void Heap_Increase_Key(Heap A, int i, int k);
void Heap_Insert(Heap A, int x);
void Print_heap(Heap A);

int main()
{
    Heap A = (Heap)malloc(sizeof(struct Data));

    Scan_array(A);

    Build_Max_Heap(A);

    Print_heap(A);

    int n = Heap_Maximum(A);

    printf("%d\n", n);

    n = Heap_Extract_Max(A);

    printf("%d\n", n);
    Print_heap(A);

    Heap_Increase_Key(A, 3, 10);

    Print_heap(A);

    Heap_Insert(A, 11);

    Print_heap(A);

    return 0;
}

void Scan_array(Heap A)
{
    scanf("%d", &A->length);

    for (int i = 0; i < A->length; i++)
    {
        scanf("%d", &A->A[i]);
    }
}

void Build_Max_Heap(Heap A)
{
    A->heap_size = A->length - 1;

    for (int i = (A->heap_size - 1) / 2; i >= 0; i--)
    {
        Max_Heapify(A, i);
    }
}

void Max_Heapify(Heap A, int i)
{
    int l = 0, r = 0, max_n = 0;

    l = Left(i);
    r = Right(i);

    if (l <= A->heap_size && A->A[i] < A->A[l])
    {
        max_n = l;
    }
    else
    {
        max_n = i;
    }

    if (r <= A->heap_size && A->A[max_n] < A->A[r])
    {
        max_n = r;
    }

    if (max_n != i)
    {
        int temp = A->A[i];
        A->A[i] = A->A[max_n];
        A->A[max_n] = temp;

        Max_Heapify(A, max_n);
    }
}

int Parent(int i)
{
    int p = (i - 1) / 2;

    return p;
}

int Left(int i)
{
    int l = (i + 1) * 2 - 1;

    return l;
}

int Right(int i)
{
    int r = (i + 1) * 2;

    return r;
}

int Heap_Maximum(Heap A)
{
    int max = A->A[0];

    return max;
}

int Heap_Extract_Max(Heap A)
{
    int max = A->A[0];

    A->A[0] = A->A[A->heap_size];
    A->heap_size--;

    Max_Heapify(A, 0);

    return max;
}

void Heap_Increase_Key(Heap A, int i, int k)
{
    A->A[i] = k;

    while (i > 0 && A->A[i] > A->A[Parent(i)])
    {
        int temp = A->A[i];
        A->A[i] = A->A[Parent(i)];
        A->A[Parent(i)] = temp;

        i = Parent(i);
    }
}

void Heap_Insert(Heap A, int x)
{
    A->heap_size++;
    
    Heap_Increase_Key(A, A->heap_size, x);
}

void Print_heap(Heap A)
{
    for (int i = 0; i <= A->heap_size; i++)
    {
        printf("%d ", A->A[i]);
    }

    printf("\n");
}