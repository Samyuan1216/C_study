#include <stdio.h>

void Scan_array(int A[], int n);
void Bubble_Sort(int A[], int n); //冒泡
void Selection_Sort(int A[], int n); //选择
void Insertion_Sort(int A[], int n); //插入
void Merge_Sort(int A[], int p, int r); //归并
void Merge(int A[], int p, int q, int r);
void Heap_Sort(int A[], int length); //堆
void Build_Max_Heap(int A[], int heap_size);
void Max_Heapify(int A[], int i, int heap_size);
int Left(int i);
int Right(int i);
void Quick_Sort(int A[], int p, int r); //快速
int Partition(int A[], int p, int r);
void Counting_Sort(int A[], int B[], int n); //计数
void Print_array(int A[], int n);

int main()
{
    int n = 0;
    int A[100000] = {0}, B[100000] = {0};

    scanf("%d", &n);

    Scan_array(A, n);

    //Bubble_Sort(A, n);
    //Selection_Sort(A, n);
    //Insertion_Sort(A, n);
    //Merge_Sort(A, 0, n - 1);
    //Heap_Sort(A, n);
    //Quick_Sort(A, 0, n - 1);
    Counting_Sort(A, B, n);

    Print_array(/*A*/B, n);

    return 0;
}

void Scan_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);
    }
}

void Bubble_Sort(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (A[j] > A[j + 1])
            {
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
            }
        }
    }
}

void Selection_Sort(int A[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int index = i;

        for (int j = i + 1; j < n; j++)
        {
            if (A[j] < A[i])
            {
                index = j;
            }
        }

        if (index != i)
        {
            int temp = A[i];
            A[i] = A[index];
            A[index] = temp;
        }
    }
}

void Insertion_Sort(int A[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int x = A[i];

        int j = i - 1;
        while (x < A[j] && j >= 0)
        {
            A[j + 1] = A[j];
            j--;
        }

        A[j + 1] = x;
    }
}

void Merge_Sort(int A[], int p, int r)
{
    if (p < r)
    {
        int q = (p + r) / 2;

        Merge_Sort(A, p, q);
        Merge_Sort(A, q + 1, r);

        Merge(A, p, q, r);
    }
}

void Merge(int A[], int p, int q, int r)
{
    int L[100000] = {}, R[100000] = {};
    int nl = q - p + 1, nr = r - q;

    for (int i = 0; i < nl; i++)
    {
        L[i] = A[p + i];
    }

    for (int i = 0; i < nr; i++)
    {
        R[i] = A[q + 1 + i];
    }

    int i = 0, j = 0, k = p;
    while (i < nl && j < nr)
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

    while (i < nl && k <= r)
    {
        A[k] = L[i];
        k++;
        i++;
    }

    while (j < nr && k <= r)
    {
        A[k] = R[j];
        k++;
        j++;
    }
}

void Heap_Sort(int A[], int length)
{
    int heap_size = length - 1;

    Build_Max_Heap(A, heap_size);

    for (int i = heap_size; i > 0; i--)
    {
        int temp = A[i];
        A[i] = A[0];
        A[0] = temp;

        heap_size--;

        Max_Heapify(A, 0, heap_size);
    }
}

void Build_Max_Heap(int A[], int heap_size)
{
    for (int i = (heap_size - 1) / 2; i >= 0; i--)
    {
        Max_Heapify(A, i, heap_size);
    }
}

void Max_Heapify(int A[], int i, int heap_size)
{
    int l = 0, r = 0, max_n = 0;

    l = Left(i);
    r = Right(i);

    if (l <= heap_size && A[l] > A[i])
    {
        max_n = l;
    }
    else
    {
        max_n = i;
    }

    if (r <= heap_size && A[r] > A[max_n])
    {
        max_n = r;
    }

    if (max_n != i)
    {
        int temp = A[i];
        A[i] = A[max_n];
        A[max_n] = temp;

        Max_Heapify(A, max_n, heap_size);
    }
}

int Left(int i)
{
    int l = (i + 1) * 2 - 1;

    return l;
}

int Right(int i)
{
    int r = (i + 1) * 2;

    return r;
}

void Quick_Sort(int A[], int p, int r)
{
    if (p < r)
    {
        int q = 0;

        q = Partition(A, p, r);

        Quick_Sort(A, p, q - 1);
        Quick_Sort(A, q + 1, r);
    }
}

int Partition(int A[], int p, int r)
{
    int x = A[r];
    int i = p - 1;

    for (int j = p; j <= r - 1; j++)
    {
        if (x > A[j])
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

void Counting_Sort(int A[], int B[], int n)
{
    int k = 0;
    int C[100000] = {};

    for (int i = 0; i < n; i++)
    {
        C[A[i]]++;

        if (A[i] > k)
        {
            k = A[i];
        }
    }

    for (int i = 1; i <= k; i++)
    {
        C[i] += C[i - 1];
    }

    for (int i = n - 1; i >= 0; i--)
    {
        B[C[A[i]] - 1] = A[i];

        C[A[i]]--;
    }
}

void Print_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        if (i != 0)
        {
            printf(" ");
        }

        printf("%d", A[i]);
    }
}