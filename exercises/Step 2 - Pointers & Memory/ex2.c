//
// Created by Guillaume on 2026-11-26.
//

#include "ex2.h"

#include <assert.h>
#include <stdio.h>

// stolen from ex1
void swap_int(int* a, int* b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

long sum(const int* arr, size_t n)
{
    long running_sum = 0;

    for (size_t i = 0; i < n; i++)
    {
        running_sum += arr[i];
    }

    return running_sum;
}

long sum_ptr(const int* arr, size_t n)
{
    long running_sum = 0;

    for (const int* ptr = arr; ptr < arr + n; ptr++)
    {
        running_sum += *ptr;
    }

    return running_sum;
}

void reverse(int* arr, size_t n)
{
    if (n < 2)
    {
        return;
    }

    size_t start = 0;
    size_t end = n - 1;

    while (start < end)
    {
        // swap_int(&arr[start], &arr[end]);
        int tmp = arr[start];
        arr[start] = arr[end];
        arr[end] = tmp;

        start++;
        end--;
    }
}

static void display_array(int* arr, size_t n)
{
    printf("array = ");
    for (size_t i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void)
{
    printf("Hello exercise 2!\n====================\n");

    int arr[] = {1, 2, 3, 4, 5};

    long result_sum = sum(arr, 5);
    long result_sum_ptr = sum_ptr(arr, 5);

    int a[] = {};
    assert(result_sum == result_sum_ptr);
    assert(sum(a, 0) == 0);
    printf("sum = %ld\n", result_sum);
    printf("sum_ptr = %ld\n", result_sum_ptr);

    reverse(arr, 5);
    display_array(arr, 5);

    int arr10[10];
    printf("size of arr10 = %zu\n", sizeof(arr10));
    assert(arr[0] == 5);
    assert(arr[4] == 1);

    int even[] = {1, 2, 3, 4};
    reverse(even, 4);
    assert(even[0] == 4);
    assert(even[3] == 1);

    int one[] = {1};
    reverse(one, 1);
    assert(one[0] == 1);
    reverse(one, 0);
    assert(one[0] == 1);

    return 0;
}
