//
// Created by Guillaume on 2026-12-01.
//

#include "ex5.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

// caller must call vec_free(v)
int vec_init(struct int_vec* v)
{
    if (v == NULL)
    {
        return -1;
    }

    int* data = malloc(sizeof(int) * 4);

    if (data == NULL)
    {
        v->data = NULL;
        v->cap = 0;
        v->len = 0;
        return -1;
    }

    v->data = data;
    v->len = 0;
    v->cap = 4;

    return 0;
}

// pattern that will be used by cstore
int vec_push(struct int_vec* v, int value)
{
    assert(v != NULL);

    if (v->len == v->cap)
    {
        const size_t new_cap = v->cap == 0 ? 4 : v->cap * 2;

        int* tmp = realloc(v->data, new_cap * sizeof(int));
        if (!tmp)
        {
            return -1;
        }

        v->cap = new_cap;
        v->data = tmp;
    }

    v->data[v->len] = value;
    v->len++;

    return 0;
}

int vec_get(const struct int_vec* v, size_t index)
{
    assert(v != NULL);
    assert(index < v->len);

    return v->data[index];
}

void vec_free(struct int_vec* v)
{
    if (v == NULL)
    {
        return;
    }

    free(v->data);
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

int main(void)
{
    printf("Hello ex 5! ====================\n");

    struct int_vec v;
    vec_init(&v);

    for (int i = 0; i < 1000; i++)
    {
        int result = vec_push(&v, i);
        assert(result == 0);
        assert(vec_get(&v, i) == i);
        assert(v.len <= v.cap);
    }

    assert(v.len == 1000);
    assert(v.cap == 1024);

    vec_free(&v);
    vec_free(&v);

    return 0;
}
