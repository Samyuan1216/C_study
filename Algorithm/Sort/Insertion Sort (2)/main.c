#include <stdio.h>

void Insertion_Sort(int A[], int n);

int main()
{
    int A[10] = {9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
    int n = 10;

    Insertion_Sort(A, n);

    for (int i = 0; i < n; i++)
    {
        printf("%d ", A[i]);
    }

    return 0;
}

void Insertion_Sort(int A[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int temp = A[i];
        
        int j = i - 1;
        for (j; j >= 0 && A[j] > temp; j--)
        {
            A[j + 1] = A[j];
        }

        A[j + 1] = temp;
    }
}