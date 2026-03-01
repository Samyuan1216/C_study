#include <stdio.h>
#include <math.h>

int Scan_array(int A[], int n);
void Radix_Sort(int A[], int n, int d);
void Counting_Sort(int A[], int n, int i);
void Print_array(int A[], int n);

int main()
{
    int A[1000] = {};
    int n = 0, d = 0;

    scanf("%d", &n);

    d = Scan_array(A, n);

    Radix_Sort(A, n, d);

    Print_array(A, n);

    return 0;
}

int Scan_array(int A[], int n)
{
    int d = 0;

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);

        int temp = 0, x = A[i];
        
        while (x > 0)
        {
            temp++;
            x /= 10;
        }

        if (temp > d)
        {
            d = temp;
        }
    }

    return d;
}

void Radix_Sort(int A[], int n, int d)
{
    for (int i = 0; i < d; i++)
    {
        Counting_Sort(A, n, i);
    }
}

void Counting_Sort(int A[], int n, int i)
{
    int B[1000] = {}, C[1000] = {};

    for (int j = 0; j < n; j++)
    {
        C[(A[j] / (int)pow(10, i)) % 10]++;
    }

    for (int j = 1; j <= 9; j++)
    {
        C[j] += C[j - 1];
    }

    for (int j = n - 1; j >= 0; j--)
    {
        B[C[(A[j] / (int)pow(10, i)) % 10] - 1] = A[j];
        C[(A[j] / (int)pow(10, i)) % 10]--;
    }

    for (int j = 0; j < n; j++)
    {
        A[j] = B[j];
    }
}

void Print_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", A[i]);
    }
}