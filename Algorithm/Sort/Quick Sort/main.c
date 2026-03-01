#include <stdio.h>

void Scan_array(int A[], int n);
void QuickSort(int A[], int p, int r);
int Partition(int A[], int p, int r);
void Print_array(int A[], int n);

int main()
{
    int n = 0;
    int A[100] = {};

    scanf("%d", &n);

    Scan_array(A, n);

    QuickSort(A, 0, n - 1);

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

void QuickSort(int A[], int p, int r)
{
    if (p < r)
    {
        int q = 0;

        q = Partition(A, p, r);

        QuickSort(A, p, q - 1);
        QuickSort(A, q + 1, r);
    }
}

int Partition(int A[], int p, int r)
{
    int x = A[r];
    int i = p - 1;

    for (int j = p; j <= r - 1; j++)
    {
        if (A[j] < x)
        {
            i++;
            
            int temp = A[i];
            A[i] = A[j];
            A[j] = temp;
        }
    }

    int temp = A[i + 1];
    A[i + 1] = A[r];
    A[r] = temp;

    return i + 1;
}

void Print_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", A[i]);
    }
}