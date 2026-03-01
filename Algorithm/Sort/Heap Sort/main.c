#include <stdio.h>
#include <stdlib.h>

typedef struct Array *PtrToArray;
struct Array
{
    int A[100];
    int length;
    int heap_size;
};
typedef PtrToArray List;

void Scan_array(List A);
void Heapsort(List A);
void Build_Max_Heap(List A);
void Max_Heapify(List A, int i);
void Print_array(List A);
int Left(int i);
int Right(int i);

int main()
{
    List A = (List)malloc(sizeof(struct Array));

    scanf("%d", &A->length);

    Scan_array(A);

    Heapsort(A);

    Print_array(A);

    return 0;
}

void Scan_array(List A)
{
    for (int i = 0; i < A->length; i++)
    {
        scanf("%d", &A->A[i]);
    }
}

void Heapsort(List A)
{
    Build_Max_Heap(A);

    for (int i = A->length - 1; i > 0; i--)
    {
        int temp = A->A[i];
        A->A[i] = A->A[0];
        A->A[0] = temp;

        A->heap_size--;

        Max_Heapify(A, 0);
    }
}

void Build_Max_Heap(List A)
{
    A->heap_size = A->length - 1;

    for(int i = A->length / 2 - 1; i >= 0; i--)
    {
        Max_Heapify(A, i);
    }
}

void Max_Heapify(List A, int i)
{
    int l = 0, r = 0;
    int largest = 0;

    l = Left(i);
    r = Right(i);

    if (l <= A->heap_size && A->A[i] < A->A[l])
    {
        largest = l;
    }
    else
    {
        largest = i;
    }

    if (r <= A->heap_size && A->A[largest] < A->A[r])
    {
        largest = r;
    }

    if (largest != i)
    {
        int temp = A->A[largest];
        A->A[largest] = A->A[i];
        A->A[i] = temp;

        Max_Heapify(A, largest);
    }
}

void Print_array(List A)
{
    for (int i = 0; i < A->length; i++)
    {
        printf("%d ", A->A[i]);
    }
}

int Left(int i)
{
    int l = 0;

    l = 2 * (i + 1) - 1;

    return l;
}

int Right(int i)
{
    int r = 0;

    r = 2 * (i + 1);

    return r;
}