#include <stdio.h>

#define MAXSIZE 100

//储存数组信息
typedef struct Subarray
{
    int low;
    int mid;
    int high;
    int sum;
} Data;

void Scan_array(int A[], int n); //读入数组
Data Find_Maximum_Subarray(int A[], Data subarray); //寻找最大子数组
Data Find_Max_Crossing_Subarray(int A[], Data subarray); //寻找中间最大子数组
Data Comparison(Data left_subarray, Data right_subarray, Data crossing_subarray); //比较大小
void Print_array(int A[], Data subarray); //输出数组

int main()
{
    int n = 0; //记录数组大小
    int A[MAXSIZE] = {0}; //数组

    scanf("%d", &n); //输入数组大小

    Scan_array(A, n); //读入

    Data subarray = {0, 0, n - 1, 0};

    subarray = Find_Maximum_Subarray(A, subarray);

    Print_array(A, subarray);

    return 0;
}

//读入数组
void Scan_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);
    }
}

//寻找最大子数组
Data Find_Maximum_Subarray(int A[], Data subarray)
{
    if (subarray.low == subarray.high) //在数组最小时中止
    {
        subarray.sum = A[subarray.low];
    }
    else //若没到最小，开始递归
    {
        subarray.mid = (subarray.low + subarray.high) / 2; //得出中间位置

        Data left_subarray = {subarray.low, 0, subarray.mid, 0};
        Data right_subarray = {subarray.mid + 1, 0, subarray.high, 0};
        Data crossing_subarray = subarray;

        left_subarray = Find_Maximum_Subarray(A, left_subarray); //左边最大和
        right_subarray = Find_Maximum_Subarray(A, right_subarray); //右边最大和
        crossing_subarray = Find_Max_Crossing_Subarray(A, crossing_subarray); //中间最大和

        subarray = Comparison(left_subarray, right_subarray, crossing_subarray); //最大和
    }

    return subarray;
}

//寻找中间最大子数组
Data Find_Max_Crossing_Subarray(int A[], Data subarray)
{
    int sum = 0, low = 0, high = 0; 
    int left_sum = -10000; //左边数组最大和
    
    //求左边数组最大和以及左边位置
    for (int i = subarray.mid; i >= subarray.low; i--)
    {
        sum += A[i];

        if (sum > left_sum)
        {
            left_sum = sum;
            low = i;
        }
    }

    int right_sum = -10000; //右边数组最大和

    sum = 0;

    //求右边数组最大和以及右边位置
    for (int i = subarray.mid + 1; i <= subarray.high; i++)
    {
        sum += A[i];

        if (sum > right_sum)
        {
            right_sum = sum;
            high = i;
        }
    }

    subarray.sum = left_sum + right_sum; //求中间总和
    subarray.low = low; //记录左边位置
    subarray.high = high; //记录右边位置

    return subarray;
}

//比较大小
Data Comparison(Data left_subarray, Data right_subarray, Data crossing_subarray)
{
    Data subarray = {0};

    if (left_subarray.sum > right_subarray.sum && left_subarray.sum > crossing_subarray.sum) //左边最大
    {
        subarray = left_subarray;
    }
    else if (right_subarray.sum > crossing_subarray.sum) //右边最大
    {
        subarray = right_subarray;
    }
    else //中间最大
    {
        subarray = crossing_subarray;
    }

    return subarray;
}

//输出数组
void Print_array(int A[], Data subarray)
{
    printf("%d\n", subarray.sum);

    for (int i = subarray.low; i <= subarray.high; i++)
    {
        printf("%d ", A[i]);
    }
}