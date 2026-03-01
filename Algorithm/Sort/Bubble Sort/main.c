#include <stdio.h>
#include <stdbool.h>

void Bubble_Sort(int A[], int n);

int main()
{
    int A[10] = {9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
    int n = 10;

    Bubble_Sort(A, n);

    for (int i = 0; i < n; i++)
    {
        printf("%d ", A[i]);
    }

    return 0;
}

void Bubble_Sort(int A[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        bool IsTrue = false;

        for (int j = 0; j < n - 1 - i; j++)
        {
            if (A[j] > A[j + 1])
            {
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;

                IsTrue = true;
            }
        }

        if (IsTrue == false)
        {
            break;
        }
    }
}