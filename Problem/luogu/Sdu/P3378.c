#include <stdio.h>
#include <stdlib.h>

struct Data
{
    int A[1000000];
    int heap_size;
};
typedef struct Data *Heap;

void Heap_main(Heap H, int n);
void Heap_Insert(Heap H);
int Heap_Minimum(Heap H);
void Heap_Extract_Min(Heap H);
void Heap_Min_Heapify(Heap H, int i);
int Left(int i);
int Right(int i);
int Parent(int i);

int main()
{
    Heap H = (Heap)malloc(sizeof(struct Data));
    H->heap_size = -1;
    int n = 0;

    scanf("%d", &n);

    Heap_main(H, n);

    return 0;
}

void Heap_main(Heap H, int n)
{
    int op = 0;

    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &op);

        int min = 0;
        
        if (op == 1)
        {
            Heap_Insert(H);
        }
        else if (op == 2)
        {
            min = Heap_Minimum(H);

            printf("%d\n", min);
        }
        else if (op == 3)
        {
            Heap_Extract_Min(H);
        }
    }
}

void Heap_Insert(Heap H)
{
    H->heap_size++;

    scanf("%d", &H->A[H->heap_size]);

    int p = Parent(H->heap_size), i = H->heap_size;

    while (H->A[p] > H->A[i])
    {
        int temp = H->A[p];
        H->A[p] = H->A[i];
        H->A[i] = temp;

        i = p;
        p = Parent(i);
    }
}

int Heap_Minimum(Heap H)
{
    int min = H->A[0];

    return min;
}

void Heap_Extract_Min(Heap H)
{
    H->A[0] = H->A[H->heap_size];
    H->heap_size--;

    Heap_Min_Heapify(H, 0);
}

void Heap_Min_Heapify(Heap H, int i)
{
    int l = 0, r = 0, min_n = 0;

    l = Left(i);
    r = Right(i);

    if (l <= H->heap_size && H->A[l] < H->A[i])
    {
        min_n = l;
    }
    else
    {
        min_n = i;
    }

    if (r <= H->heap_size && H->A[r] < H->A[min_n])
    {
        min_n = r;
    }

    if (min_n != i)
    {
        int temp = H->A[min_n];
        H->A[min_n] = H->A[i];
        H->A[i] = temp;

        Heap_Min_Heapify(H, min_n);
    }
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

int Parent(int i)
{
    int p = (i - 1) / 2;

    return p;
}