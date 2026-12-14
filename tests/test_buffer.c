//
// Created by Guillaume on 2026-12-06.
//

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "buffer.h"
#include "check.h"

static void test_buf_init(void)
{
    struct buffer buf;

    CHECK(buf_init(&buf) == 0);
    CHECK(buf.len == 0);
    CHECK(buf.cap == BUF_INITIAL_CAP);
    CHECK(buf.data != NULL);

    buf_free(&buf);

    printf("test_buf_init passed!\n");
}

static void test_buf_free(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    buf_free(&buf);
    CHECK(buf.data == NULL);
    CHECK(buf.cap == 0);
    CHECK(buf.len == 0);

    // double free is safe
    buf_free(&buf);
    CHECK(buf.data == NULL);
    CHECK(buf.cap == 0);
    CHECK(buf.len == 0);

    // append after free
    CHECK(buf_append(&buf, "x", 1) == 0);
    CHECK(memcmp(buf.data, "x", 1) == 0);
    CHECK(buf.cap == BUF_INITIAL_CAP);
    CHECK(buf.len == 1);

    buf_free(&buf);

    printf("test_buf_free passed!\n");
}

static void test_buf_append(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    // append small
    CHECK(buf_append(&buf, "hello", 5) == 0);
    CHECK(buf.len == 5);
    CHECK(memcmp(buf.data, "hello", 5) == 0);

    // append twice
    CHECK(buf_append(&buf, " world", 6) == 0);
    CHECK(memcmp(buf.data, "hello world", 11) == 0);
    CHECK(buf.len == 11);

    // append nothing
    buf_free(&buf);
    CHECK(buf.data == NULL);
    CHECK(buf.cap == 0);
    CHECK(buf_append(&buf, NULL, 0) == 0);
    CHECK(buf.len == 0);
    CHECK(buf.data == NULL);

    printf("test_buf_append passed!\n");
}

static void test_buf_append_cstr(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    CHECK(buf_append_cstr(&buf, "hello") == 0);
    CHECK(buf.len == 5);
    CHECK(memcmp(buf.data, "hello", 5) == 0);

    buf_free(&buf);

    printf("test_buf_append_cstr passed!\n");
}

static void test_growth_buf_append(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    unsigned char byte = 'A';
    unsigned char expected[1000];
    memset(expected, byte, sizeof(expected));

    // 1000 bytes one at a time
    for (int i = 0; i < 1000; i++)
    {
        CHECK(buf_append(&buf, &byte, 1) == 0);
    }
    CHECK(buf.len == 1000);
    CHECK(buf.cap >= buf.len);
    CHECK(memcmp(buf.data, expected, sizeof(expected)) == 0);
    buf_free(&buf);

    // geometric growth
    CHECK(buf_init(&buf) == 0);
    size_t capacity_changes = 0;
    size_t previous_cap = buf.cap;

    for (size_t i = 0; i < 100000; i++)
    {
        CHECK(buf_append(&buf, &byte, 1) == 0);

        if (buf.cap != previous_cap)
        {
            capacity_changes++;
            previous_cap = buf.cap;
        }
    }

    CHECK(buf.len == 100000);
    CHECK(capacity_changes < 20);
    buf_clear(&buf);

    // big single append
    unsigned char block[10000];

    for (size_t i = 0; i < sizeof(block); i++)
    {
        block[i] = (unsigned char)(i % 256);
    }

    CHECK(buf_append(&buf, &block, sizeof(block)) == 0);
    CHECK(buf.len == sizeof(block));
    CHECK(memcmp(buf.data, block, sizeof(block)) == 0);

    buf_free(&buf);

    printf("test_growth_buf_append passed!\n");
}

static void test_buf_reserve(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    CHECK(buf_reserve(&buf, 500) == 0);
    CHECK(buf.cap - buf.len >= 500);
    CHECK(buf.len == 0);
    const size_t capacity = buf.cap;

    CHECK(buf_reserve(&buf, 100) == 0);
    CHECK(buf.cap - buf.len >= 500);
    CHECK(buf.len == 0);
    CHECK(buf.cap == capacity);

    buf_free(&buf);

    printf("test_buf_reserve passed!\n");
}

static void test_buf_consume(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    unsigned char block[64];

    for (size_t i = 0; i < sizeof(block); i++)
    {
        block[i] = (unsigned char)i;
    }

    CHECK(buf_append(&buf, block, sizeof(block)) == 0);
    CHECK(buf.len == 64);

    // consume 40
    buf_consume(&buf, 40);
    CHECK(buf.len == 24);
    for (size_t i = 0; i < 24; i++)
    {
        CHECK(buf.data[i] == (unsigned char)(40 + i));
    }

    // consume zero
    buf_consume(&buf, 0);
    CHECK(buf.len == 24);
    for (size_t i = 0; i < 24; i++)
    {
        CHECK(buf.data[i] == (unsigned char)(40 + i));
    }

    // append after consume
    CHECK(buf.len == 24);
    CHECK(buf_append(&buf, "hep", 3) == 0);
    CHECK(buf.len == 27);
    for (size_t i = 0; i < 24; i++)
    {
        CHECK(buf.data[i] == (unsigned char)(40 + i));
    }
    CHECK(buf.data[24] == (unsigned char)'h');
    CHECK(buf.data[25] == (unsigned char)'e');
    CHECK(buf.data[26] == (unsigned char)'p');

    // consume everything
    size_t cap1 = buf.cap;
    buf_consume(&buf, 27);
    CHECK(buf.len == 0);
    CHECK(buf.cap == cap1);

    buf_free(&buf);

    printf("test_buf_consume passed!\n");
}

static void test_buf_shrink_to_fit(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    unsigned char block[130];

    for (size_t i = 0; i < sizeof(block); i++)
    {
        block[i] = (unsigned char)(i % 256);
    }
    CHECK(buf_append(&buf, &block, sizeof(block)) == 0);
    CHECK(buf.len == sizeof(block));
    CHECK(buf.cap == 256);

    buf_shrink_to_fit(&buf);
    CHECK(buf.len == sizeof(block));
    CHECK(buf.cap == sizeof(block));

    buf_consume(&buf, sizeof(block) - 5);
    buf_shrink_to_fit(&buf);
    CHECK(buf.len == 5);
    CHECK(buf.cap == BUF_INITIAL_CAP);

    buf_free(&buf);

    printf("test_buf_shrink_to_fit passed!\n");
}

static void test_binary_safety(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    unsigned char block[] = {'a', 0, 'b', 0, 'c'};

    CHECK(buf_append(&buf, block, 5) == 0);
    CHECK(buf.len == 5);
    CHECK(buf.data[1] == 0);
    CHECK(buf.data[2] == 'b');

    buf_free(&buf);

    printf("test_binary_safety passed!\n");
}

static void test_clear_reuse(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    CHECK(buf_append(&buf, "hello", 5) == 0);
    CHECK(buf.len == 5);
    size_t capacity = buf.cap;

    buf_clear(&buf);
    CHECK(buf.len == 0);
    CHECK(buf.cap == capacity);

    CHECK(buf_append(&buf, "hello", 5) == 0);
    CHECK(buf.len == 5);
    CHECK(memcmp(buf.data, "hello", 5) == 0);

    buf_free(&buf);

    printf("test_clear_reuse passed!\n");
}

static void test_overflow(void)
{
    struct buffer buf;
    CHECK(buf_init(&buf) == 0);

    CHECK(buf_append(&buf, "hello", 5) == 0);
    size_t capacity = buf.cap;
    size_t len = buf.len;
    unsigned char* data = buf.data;

    CHECK(buf_append(&buf, "hep", SIZE_MAX) == -1);
    CHECK(buf.len == len);
    CHECK(buf.cap == capacity);
    CHECK(buf.data == data);
    CHECK(memcmp(buf.data, "hello", 5) == 0);

    CHECK(buf_reserve(&buf, SIZE_MAX) == -1);
    CHECK(buf.len == len);
    CHECK(buf.cap == capacity);
    CHECK(memcmp(buf.data, "hello", 5) == 0);

    buf_free(&buf);

    printf("test_overflow passed!\n");
}

int main(void)
{
    test_buf_init();
    test_buf_free();
    test_buf_append();
    test_buf_append_cstr();
    test_buf_reserve();
    test_growth_buf_append();
    test_buf_consume();
    test_buf_shrink_to_fit();
    test_binary_safety();
    test_clear_reuse();
    test_overflow();

    printf("All tests passed!\n");

    return 0;
}
