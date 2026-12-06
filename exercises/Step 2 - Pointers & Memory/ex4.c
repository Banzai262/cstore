//
// Created by Guillaume on 2026-11-29.
//

#include "ex4.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

// caller owns the result, free with point_destroy
struct point *point_create(int x, int y)
{
    struct point *ptr = malloc(sizeof(struct point));

    if (ptr == NULL)
    {
        return NULL;
    }

    ptr->x = x;
    ptr->y = y;

    return ptr;
}

void point_destroy(struct point *p)
{
    // pas besoin, free(NULL) est déjà no op
    // if (p == NULL)
    // {
    //     return;
    // }

    free(p);
}

void point_translate(struct point *p, int dx, int dy)
{
    assert(p != NULL);

    p->x += dx;
    p->y += dy;
}

int main(void)
{
    printf("Hello exercise 4!\n====================\n");

    struct point *p1 = point_create(1, 1);
    struct point *p2 = point_create(2, 2);
    struct point *p3 = point_create(3, 3);

    point_translate(p1, 5, 5);
    point_translate(p2, 0, -2);
    point_translate(p3, -10, -10);

    assert(p1->x == 6 && p1->y == 6);
    assert(p2->x == 2 && p2->y == 0);

    p3->x = -2;
    p3->y = -2;
    assert(p3->x == -2 && p3->y == -2);

    point_destroy(p1);
    point_destroy(p2);
    point_destroy(p3);
    point_destroy(NULL);
}

