#include <stdio.h>

void Quick_Sort_Tail_Call(int A[], int left, int right);
int Partition_median(int A[], int left, int right);
int median_Three(int A[], int left, int mid, int right);
void swap(int A[], int i, int j);

int main()
{
    int A[10] = {9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
    int n = 10;

    Quick_Sort_Tail_Call(A, 0, n - 1);

    for (int i = 0; i < n; i++)
    {
        printf("%d ", A[i]);
    }

    return 0;
}

void Quick_Sort_Tail_Call(int A[], int left, int right)
{
    while (left < right)
    {
        int pivot = Partition_median(A, left, right);

        if (pivot - left > right - pivot)
        {
            Quick_Sort_Tail_Call(A, left, pivot - 1);

            left = pivot + 1;
        }
        else
        {
            Quick_Sort_Tail_Call(A, pivot + 1, right);

            right = pivot - 1;
        }
    }
}

int Partition_median(int A[], int left, int right)
{
    int i = left, r = right;
    int med = median_Three(A, left, (left + right) / right, right);

    swap(A, left, med);

    while (i < r)
    {
        while (i < r && A[r] >= A[left])
        {
            r--;
        }

        while (i < r && A[i] <= A[left])
        {
            i++;
        }

        swap(A, i, r);
    }

    swap(A, left, i);

    return i;
}

int median_Three(int A[], int left, int mid, int right)
{
    int med = 0;

    if ((A[left] <= A[mid] && A[left] >= A[right]) || (A[left] <= A[right] && A[left] >= A[mid]))
    {
        med = left;
    }
    else if ((A[right] <= A[mid] && A[right] >= A[left]) || (A[right] <= A[left] && A[right] >= A[mid]))
    {
        med = right;
    }
    else
    {
        med = mid;
    }

    return med;
}

void swap(int A[], int i, int j)
{
    int temp = A[i];
    A[i] = A[j];
    A[j] = temp;
}