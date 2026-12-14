//
// Created by Guillaume on 2026-12-13.
//

#ifndef CSTORE_CHECK_H
#define CSTORE_CHECK_H

#include <stdio.h>
#include <stdlib.h>

/* Like assert(), but always active: it is never compiled out by NDEBUG. */
#define CHECK(cond)                                                      \
    do {                                                                 \
        if (!(cond)) {                                                   \
            fprintf(stderr, "%s:%d: CHECK failed: %s\n",                 \
                    __FILE__, __LINE__, #cond);                          \
            abort();                                                     \
        }                                                                \
    } while (0)

#endif //CSTORE_CHECK_H
