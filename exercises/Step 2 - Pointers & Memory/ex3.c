//
// Created by Guillaume on 2026-11-28.
//

#include "ex3.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t my_strlen(const char *s)
{
    size_t i = 0;
    while (s[i] != '\0')
    {
        i++;
    }

    return i;
}

void my_strcpy(char *dst, const char *src)
{
    assert(dst != NULL && src != NULL);

    while (*src != '\0')
    {
        *dst = *src;
        dst++;
        src++;
    }

    *dst = '\0';
}

// caller owns the result and must free it
char *my_strdup(const char *s)
{
    assert(s != NULL);

    char *ptr = NULL;
    ptr = malloc(my_strlen(s) + 1);

    if (ptr == NULL)
    {
        return NULL;
    }

    my_strcpy(ptr, s);
    return ptr;
}

int main(void)
{
    printf("Hello exercise 3!\n====================\n");

    char empty[] = "";
    char hello[] = "hello";
    assert(my_strlen(empty) == 0);
    assert(my_strlen(hello) == 5);
    printf("Size of empty string: %lu\n", my_strlen(empty));
    printf("Size of hello string: %lu\n", my_strlen(hello));

    char buf[20];
    my_strcpy(buf, "hello world!");
    printf("Dest string: %s\n", buf);
    assert(strcmp(buf, "hello world!") == 0);

    char buf2[20];
    my_strcpy(buf2, "");
    printf("Dest string: %s\n", buf2);
    assert(buf2[0] == '\0');

    char hep[] = "hep";
    char *result;

    result = my_strdup(hep);
    printf("Result string: %s\n", result);
    assert(strcmp(result, "hep") == 0);
    assert(hep != result);
    result[1] = 'G';
    assert(strcmp(result, "hep") != 0);
    assert(strcmp(hep, "hep") == 0);
    printf("Result string again: %s\n", result);
    free(result);

    char *empty2;
    empty2 = my_strdup("");
    assert(strcmp(empty2, "") == 0);
    free(empty2);
}
