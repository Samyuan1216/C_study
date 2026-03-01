#include <stdio.h>
#include <stdlib.h>

struct Data
{
    double A[100];
    int length;
};
typedef struct Data *Array;

typedef struct Node *PtrToNode;
struct Node
{
    double n;
    PtrToNode last;
    PtrToNode next;
};
typedef PtrToNode Bucket;

void Scan_array(Array A);
void Bucket_Sort(Array A);
void Scan_node(Array A, Bucket B[], int i, int j);
void Insertion_Sort(Bucket B[], int i);
void Print_node(Array A, Bucket B[]);
void Print_array(Array A);

int main()
{
    Array A = (Array)malloc(sizeof(struct Data));

    Scan_array(A);

    Bucket_Sort(A);

    Print_array(A);

    return 0;
}

void Scan_array(Array A)
{
    scanf("%d", &A->length);

    for (int i = 0; i < A->length; i++)
    {
        scanf("%lf", &A->A[i]);
    }
}

void Bucket_Sort(Array A)
{
    Bucket B[100] = {NULL};

    for (int i = 0; i < A->length; i++)
    {
        Scan_node(A, B, i, (int)(A->length * A->A[i]));
    }

    for (int i = 0; i < A->length; i++)
    {
        Insertion_Sort(B, i);
    }

    Print_node(A, B);
}

void Scan_node(Array A, Bucket B[], int i, int j)
{
    if (B[j] == NULL)
    {
        B[j] = (Bucket)malloc(sizeof(struct Node));

        B[j]->n = A->A[i];
        B[j]->last = NULL;
        B[j]->next = NULL;
    }
    else
    {
        Bucket temp = B[j]->next, temp_l = B[j];

        while (temp != NULL)
        {
            temp_l = temp;
            temp = temp->next;
        }

        temp = (Bucket)malloc(sizeof(struct Node));
        temp_l->next = temp;
        temp->n = A->A[i];
        temp->last = temp_l;
        temp->next = NULL;
    }
}

void Insertion_Sort(Bucket B[], int i)
{
    if (B[i] != NULL)
    {
        Bucket temp_1 = B[i]->next;

        while (temp_1 != NULL)
        {
            Bucket temp = temp_1;

            while (temp->last != NULL && temp->n < temp->last->n)
            {
                double x = temp->n;
                temp->n = temp->last->n;
                temp->last->n = x;

                temp = temp->last;
            }

            temp_1 = temp_1->next;
        }
    }
}

void Print_node(Array A, Bucket B[])
{
    for (int i = 0, j = 0; i < A->length && j < A->length; i++)
    {
        while (B[i] != NULL)
        {
            A->A[j] = B[i]->n;

            B[i] = B[i]->next;
            j++;
        }
    }
}

void Print_array(Array A)
{
    for (int i = 0; i < A->length; i++)
    {
        printf("%lf ", A->A[i]);
    }
}