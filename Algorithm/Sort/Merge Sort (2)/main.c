#include <stdio.h>

#define MAXSIZE 100

void Scan_array(int A[], int n);
void Merge_sort(int A[], int p, int r);
void Merge(int A[], int p, int q, int r);
void Print_array(int A[], int n);

int main()
{
    int n = 0;
    int A[MAXSIZE] = {0};

    scanf("%d", &n);

    Scan_array(A, n);

    Merge_sort(A, 0, n - 1);

    Print_array(A, n);

    return 0;
}

void Scan_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);
    }
}

void Merge_sort(int A[], int p, int r)
{
    if (p < r)
    {
        int q = 0;

        q = (p + r) / 2;

        Merge_sort(A, p, q);
        Merge_sort(A, q + 1, r);
        Merge(A, p, q, r);
    }
}

void Merge(int A[], int p, int q, int r)
{
    int L[MAXSIZE] = {0}, R[MAXSIZE] = {0};
    int n1 = 0, n2 = 0;

    n1 = q - p + 1;
    n2 = r - q;

    for (int i = 0; i < n1; i++)
    {
        L[i] = A[p + i];
    }

    for (int j = 0; j < n2; j++)
    {
        R[j] = A[q + j + 1];
    }

    int i = 0, j = 0, k = p;
    while (i < n1 && j < n2)
    {
        if (L[i] < R[j])
        {
            A[k] = L[i];
            i++;
        }
        else
        {
            A[k] = R[j];
            j++;
        }
        
        k++;
    }

    while (i < n1 && k <= r)
    {
        A[k] = L[i];
        i++;
        k++;
    }

    while (j < n2 && k <= r)
    {
        A[k] = R[j];
        j++;
        k++;
    }
}

void Print_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d", A[i]);
    }
}