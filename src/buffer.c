//
// Created by Guillaume on 2026-12-06.
//

#include "buffer.h"

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static void check_invariants(const struct buffer *buf)
{
    (void)buf;

    assert(buf->len <= buf->cap);

    if (buf->cap == 0)
    {
        assert(buf->data == NULL);
    }

    if (buf->cap > 0)
    {
        assert(buf->data != NULL);
    }
}

// caller must free
int buf_init(struct buffer *buf)
{
    assert(buf != NULL);

    unsigned char* data = malloc(BUF_INITIAL_CAP);

    if (data == NULL)
    {
        buf->data = NULL;
        buf->cap = 0;
        buf->len = 0;
        return -1;
    }

    buf->data = data;
    buf->len = 0;
    buf->cap = BUF_INITIAL_CAP;

    check_invariants(buf);
    return 0;
}

void buf_free(struct buffer *buf)
{
    assert(buf != NULL);

    free(buf->data);
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;

    check_invariants(buf);
}

void buf_clear(struct buffer *buf)
{
    assert(buf != NULL);

    buf->len = 0;

    check_invariants(buf);
}

int buf_reserve(struct buffer *buf, size_t extra)
{
    assert(buf != NULL);

    // overflow check
    if (extra > SIZE_MAX - buf->len)
    {
        return -1;
    }

    const size_t needed = buf->len + extra;

    // already enough space
    if (needed <= buf->cap)
    {
        return 0;               /* also covers extra == 0 */
    }

    // reserve
    size_t new_cap = buf->cap > 0 ? buf->cap: BUF_INITIAL_CAP;

    while (new_cap < needed)
    {
        if (new_cap > SIZE_MAX / 2)
        {
            new_cap = needed;
            break;
        }
        new_cap *= 2;
    }

    unsigned char* tmp = realloc(buf->data, new_cap);
    if (tmp == NULL)
    {
        return -1;
    }

    buf->data = tmp;
    buf->cap = new_cap;

    check_invariants(buf);
    return 0;
}

// src must not point inside buf->data
int buf_append(struct buffer *buf, const void *src, size_t n)
{
    assert(buf != NULL);

    // successful no-op
    if (n == 0)
    {
        return 0;
    }

    assert(src != NULL);

    int reserved = buf_reserve(buf, n);
    if (reserved != 0)
    {
        return -1;
    }

    memcpy(buf->data + buf->len, src, n);
    buf->len += n;

    check_invariants(buf);
    return 0;
}

int buf_append_cstr(struct buffer *buf, const char *s)
{
    assert(buf != NULL);
    assert(s != NULL);

    int result = buf_append(buf, s, strlen(s));

    check_invariants(buf);
    return result;
}

void buf_consume(struct buffer *buf, size_t n)
{
    assert(buf != NULL);
    assert(n <= buf->len);

    // successful no-op
    if (n == 0)
    {
        return;
    }

    memmove(buf->data, buf->data + n, buf->len - n);
    buf->len -= n;

    check_invariants(buf);
}

void buf_shrink_to_fit(struct buffer *buf)
{
    assert(buf != NULL);

    size_t target = buf->len > BUF_INITIAL_CAP ? buf->len : BUF_INITIAL_CAP;
    if (buf->cap <= target)
    {
        return;
    }

    unsigned char* tmp = realloc(buf->data, target);
    if (tmp == NULL)
    {
        return;
    }

    buf->data = tmp;
    buf->cap = target;

    check_invariants(buf);
}
