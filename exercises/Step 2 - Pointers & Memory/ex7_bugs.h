//
// Created by Guillaume on 2026-12-04.
//

#ifndef CSTORE_EX7_BUGS_H
#define CSTORE_EX7_BUGS_H

struct node
{
    int value;
    struct node* next;
};

static void case1_double_free(void);
static void case2_return_local(void);
static void case3_off_by_one(void);
static void case4_use_after_free(void);

#endif //CSTORE_EX7_BUGS_H
