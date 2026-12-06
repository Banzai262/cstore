//
// Created by Guillaume on 2026-12-01.
//

#ifndef CSTORE_EX5_H
#define CSTORE_EX5_H

#include <stddef.h>

struct int_vec
{
    int *data;
    size_t len; // how many elements are there
    size_t cap; // how many elements can fit in this allocation
};

int vec_init(struct int_vec *v);

int vec_push(struct int_vec *v, int value);

int vec_get(const struct int_vec *v, size_t index);

void vec_free(struct int_vec *v);

#endif //CSTORE_EX5_H
