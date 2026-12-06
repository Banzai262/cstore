//
// Created by Guillaume on 2026-12-04.
//

#include "ex7_bugs.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void case1_double_free(void)
{
    struct node head;
    head.next = malloc(sizeof(struct node));
    if (head.next == NULL)
    {
        return;
    }

    free(head.next);
    free(head.next);
}

static int* bad(void)
{
    int x = 5;
    return &x;
}

static void case2_return_local(void)
{
    int result = *bad();
    printf("result is %d\n", result);
}

static void case3_off_by_one(void)
{
    char hello[] = "hello";

    char *hep = NULL;
    hep = (char*)malloc(strlen(hello));
    strcpy(hep, hello);
}

static void case4_use_after_free(void)
{
    struct node head;
    head.next = malloc(sizeof(struct node));
    if (head.next == NULL)
    {
        return;
    }

    head.next->value = 1;

    free(head.next);
    printf("head.next.value is %d\n", head.next->value);
}

int main(int argc, char* argv[])
{
    printf("Hello ex7!\n");

    if (argc < 2)
    {
        fprintf(stderr, "usage: %s <case 1-4>\n", argv[0]);
        return 1;
    }
    switch (atoi(argv[1]))
    {
    case 1: case1_double_free();
        break;
    case 2: case2_return_local();
        break;
    case 3: case3_off_by_one();
        break;
    case 4: case4_use_after_free();
        break;
    default: fprintf(stderr, "unknown case\n");
        return 1;
    }
    return 0;
}
