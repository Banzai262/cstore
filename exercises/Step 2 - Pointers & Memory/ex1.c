//
// Created by Guillaume on 2026-11-25.
//
#include <stdio.h>
#include <assert.h>
#include "ex1.h"

void swap_int(int* a, int* b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// Array en paramètre (comme ici), la fonction reçoit un pointer vers le premier élément, d'où l'utilité du paramètre n
void min_max(const int* arr, const size_t n, int* out_min, int* out_max)
{
    assert(n > 0);

    *out_min = arr[0];
    *out_max = arr[0];

    for (size_t i = 1; i < n; i++)
    {
        if (arr[i] > *out_max)
        {
            *out_max = arr[i];
        }

        if (arr[i] < *out_min)
        {
            *out_min = arr[i];
        }
    }
}

int main(void)
{
    printf("Hello exercise 1!\n====================\n");

    int x = 1;
    int y = 2;
    swap_int(&x, &y);
    assert(x == 2);
    assert(y == 1);

    x = 1;
    swap_int(&x, &x);
    assert(x == 1);

    int min = 0;
    int max = 0;
    int arr1[4] = {10, 20, 30, 40};
    min_max(arr1, 4, &min, &max);
    assert(min == 10);
    assert(max == 40);

    int arr2[4] = {200, 300, 400, 100};
    min_max(arr2, 4, &min, &max);
    assert(min == 100);
    assert(max == 400);

    int arr3[1] = {69};
    min_max(arr3, 1, &min, &max);
    assert(min == 69);
    assert(max == 69);

    int arr4[4] = {69, 70, 70, 70};
    min_max(arr4, 4, &min, &max);
    assert(min == 69);
    assert(max == 70);

    int arr5[4] = {70, 70, 70, 70};
    min_max(arr5, 4, &min, &max);
    assert(min == 70);
    assert(max == 70);

    int arr[4] = {10, 20, 30, 40};
    int local = 5;

    printf("local address = %p\n", (void *)&local);
    for (int i = 0; i < 4; i++)
    {
        printf("arr[%d] = %p\n", i, (void *)&arr[i]);
    }

    return 0;
}
