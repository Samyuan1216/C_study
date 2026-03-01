#include <stdio.h>

void Scan_array(int A[], int m);
void Counting_Sort(int A[], int B[], int m, int n);
void print_array(int B[], int m);

int main()
{
    int m = 0, n = 0;
    int A[2000000] = {}, B[2000000] = {};

    scanf("%d %d", &n, &m);

    Scan_array(A, m);

    Counting_Sort(A, B, m, n);

    print_array(B, m);

    return 0;
}

void Scan_array(int A[], int m)
{
    for (int i = 0; i < m; i++)
    {
        scanf("%d", &A[i]);
    }
}

void Counting_Sort(int A[], int B[], int m, int n)
{
    int C[999] = {};

    for (int j = 0; j < m; j++)
    {
        C[A[j]]++;
    }

    for (int i = 1; i <= n; i++)
    {
        C[i] += C[i - 1];
    }

    for(int j = m - 1; j >= 0; j--)
    {
        B[C[A[j]] - 1] = A[j];
        C[A[j]]--;
    }
}

void print_array(int B[], int m)
{
    for (int i = 0; i < m; i++)
    {
        printf("%d ", B[i]);
    }
}