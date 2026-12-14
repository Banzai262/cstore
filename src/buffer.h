//
// Created by Guillaume on 2026-12-06.
//

#ifndef CSTORE_BUFFER_H
#define CSTORE_BUFFER_H

#include <stddef.h>

#define BUF_INITIAL_CAP 64

/**
 * struct buffer belongs to the caller and data belongs to the buffer
 * caller must free with buf_free(buf)
 * fields are read-only for callers, and pointers into data don't survive a call that can grow it
 * returns -1 and leaves buffer unchanged if failure, otherwise returns 0 (if applicable)
 */
struct buffer
{
    unsigned char* data;    /* heap block owned by the buffer, or NULL */
    size_t len;             /* bytes in use */
    size_t cap;             /* bytes allocated */
};

// TODO will be moved
struct bytes
{
    const unsigned char* ptr;
    size_t len;
};

// data = NULL, cap = 0, len = 0 if fails
int buf_init(struct buffer *buf);

void buf_free(struct buffer *buf);

void buf_clear(struct buffer *buf);

int buf_reserve(struct buffer *buf, size_t extra);

// src must not point inside buf->data
int buf_append(struct buffer *buf, const void *src, size_t n);

int buf_append_cstr(struct buffer *buf, const char *s);

void buf_consume(struct buffer *buf, size_t n);

// keeps the old block if shrink fails
void buf_shrink_to_fit(struct buffer *buf);

#endif //CSTORE_BUFFER_H
