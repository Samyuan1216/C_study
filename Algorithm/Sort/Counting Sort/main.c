#include <stdio.h>

int Scan_array(int A[], int n);
void Counting_Sort(int A[], int B[], int n, int k);
void Print_array(int A[], int n);

int main()
{
    int n = 0, k = 0;
    int A[100] = {}, B[100] = {};

    scanf("%d", &n);

    k = Scan_array(A, n);

    Counting_Sort(A, B, n, k);

    Print_array(B, n);

    return 0;
}

int Scan_array(int A[], int n)
{
    int k = 0;

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);

        if (k < A[i])
        {
            k = A[i];
        }
    }

    return k;
}

void Counting_Sort(int A[], int B[], int n, int k)
{
    int C[100] = {};

    for (int j = 0; j < n; j++)
    {
        C[A[j]]++;
    }

    for (int i = 1; i <= k; i++)
    {
        C[i] += C[i - 1];
    }

    for (int j = n - 1; j >= 0; j--)
    {
        B[C[A[j]] - 1] = A[j];
        C[A[j]]--;
    }
}

void Print_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", A[i]);
    }
}