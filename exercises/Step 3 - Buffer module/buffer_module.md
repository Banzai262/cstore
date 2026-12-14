# Step 3 and 4: The Buffer Module and Project Structure

This is the first real cstore module. It is Exercise 5 (`int_vec`) grown up: bytes instead of ints, an overflow check, and a few extra operations. Fill in the **Answer** sections directly in this file and tick the checkboxes as you go.

## Why this module exists

Almost everything later in cstore sits on top of it:

- **RESP parser:** each client's incoming bytes accumulate in a buffer until a full command is available.
- **Reply writer:** replies are built in a buffer, then written to the socket.
- **Snapshot writer:** the snapshot file contents can be assembled in a buffer.

Get the ownership rules and failure behavior right here, and the later modules become much simpler.

---

## 1. Project structure

```
cstore/
├── CMakeLists.txt
├── NOTES.md
├── .gitignore
├── src/
│   ├── main.c          (server entry point, nearly empty for now)
│   ├── buffer.h
│   └── buffer.c
├── tests/
│   └── test_buffer.c
└── exercises/          (optional: your Step 1 and 2 work, kept out of src/)
```

Rules for the layout:

- `src/` holds only real cstore code. Move your exercises into `exercises/` (or a separate scratch repo).
- Every module is a `.h`/`.c` pair with the same base name.
- Every `.c` file includes **its own header first**, then standard headers.
- Every module gets a matching `tests/test_<module>.c`.
- `main.c` contains no logic beyond starting things up. Everything testable lives in the library.

### CMake layout

Split the build into a library (everything except `main`), the server executable, and one test executable per module:

```cmake
cmake_minimum_required(VERSION 3.16)
project(cstore C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Werror)

set(CMAKE_C_FLAGS_DEBUG "-g -O0 -fsanitize=address,undefined")
set(CMAKE_EXE_LINKER_FLAGS_DEBUG "-fsanitize=address,undefined")

# Everything except main goes in the library.
add_library(cstore_core STATIC
    src/buffer.c
)
target_include_directories(cstore_core PUBLIC src)

# The server.
add_executable(cstore src/main.c)
target_link_libraries(cstore PRIVATE cstore_core)

# Tests.
enable_testing()
add_executable(test_buffer tests/test_buffer.c)
target_link_libraries(test_buffer PRIVATE cstore_core)
add_test(NAME buffer COMMAND test_buffer)
```

Notes:

- `target_include_directories(... PUBLIC src)` lets tests write `#include "buffer.h"` without `../src/` paths.
- Run the tests in a **Debug** build. Release builds define `NDEBUG`, which compiles every `assert()` away, so your tests would check nothing.
- `ctest --output-on-failure` runs all registered tests. A test that calls `assert` and fails exits non-zero, which `ctest` reports as a failure.

---

## 2. Design

```c
struct buffer {
    unsigned char *data;  /* heap block owned by the buffer, or NULL */
    size_t len;           /* bytes in use */
    size_t cap;           /* bytes allocated */
};
```

- **Binary-safe.** The content can contain `'\0'` or any byte. The length is always explicit, and nothing in the module treats `data` as a C string.
- **The struct is the caller's, the `data` is the buffer's.** The caller decides where the struct lives (typically stack, or inside a larger struct such as a client). Only `data` is heap-allocated.
- **Invariants** (true before and after every function call):
  1. `len <= cap`
  2. `data == NULL` if and only if `cap == 0`
  3. `data` came from `malloc`/`realloc` and is released only by `buf_free`
- **Public fields.** Callers may read `b->data` and `b->len` directly, but must never write them, and must never keep a pointer into `data` across a call that can grow the buffer (it may move).

### Constants

```c
#define BUF_INITIAL_CAP 64
```

---

## 3. API specification

Return convention, as in the exercises: `int` functions return `0` on success and `-1` on failure. **On failure, the buffer must be exactly as it was before the call** (valid and unchanged).

### `int buf_init(struct buffer *b);`

- Allocates `BUF_INITIAL_CAP` bytes. Sets `len = 0`, `cap = BUF_INITIAL_CAP`. Returns `0`.
- On `malloc` failure: sets `data = NULL`, `len = 0`, `cap = 0` and returns `-1`.
- `assert(b != NULL)`.

### `void buf_free(struct buffer *b);`

- Frees `data` and resets the struct to `data = NULL`, `len = 0`, `cap = 0`.
- Safe to call twice in a row, and safe on a buffer whose `buf_init` failed.
- `assert(b != NULL)`.

### `void buf_clear(struct buffer *b);`

- Sets `len = 0` but **keeps the allocation**, so a buffer can be reused without reallocating. Does not free anything.

### `int buf_reserve(struct buffer *b, size_t extra);`

- Guarantees that `cap - len >= extra`, growing the allocation if needed. Returns `0` on success.
- **Overflow check first:** if `extra > SIZE_MAX - b->len`, return `-1` without touching anything. (`SIZE_MAX` is in `<stdint.h>`.)
- Growth strategy: start from the current `cap` (or `BUF_INITIAL_CAP` if `cap == 0`), double until it is at least `len + extra`. If doubling itself would overflow, use `len + extra` exactly.
- Use the `realloc` temporary pattern. Only assign `data` and `cap` after `realloc` succeeds.
- If there is already enough room, do nothing and return `0`.
- `extra == 0` returns `0` and does nothing.

### `int buf_append(struct buffer *b, const void *src, size_t n);`

- Appends `n` bytes from `src` to the end: calls `buf_reserve(b, n)`, then `memcpy`, then `len += n`.
- `n == 0` is a successful no-op, and `src` may be `NULL` in that case. (`memcpy` with a `NULL` pointer is undefined behavior even when `n` is 0, so don't call it.)
- `assert(src != NULL)` when `n > 0`.
- **Precondition, document it in the header:** `src` must not point inside `b->data`. If it did, `realloc` could move the block and leave `src` dangling.

### `int buf_append_cstr(struct buffer *b, const char *s);`

- Convenience: appends the characters of `s` **without** the terminating `'\0'`. Used later for replies like `"+OK\r\n"`.
- Implemented with `strlen` and `buf_append`.

### `void buf_consume(struct buffer *b, size_t n);`

- Removes the first `n` bytes: the remaining bytes move to the front (`memmove`, not `memcpy`, because the regions overlap) and `len -= n`.
- `assert(n <= b->len)`.
- `n == 0` is a no-op. `n == len` leaves an empty buffer (allocation kept).
- The RESP parser will use this to drop an already-parsed command from a client's input.

---

## 4. Requirements checklist

- [x] Every function asserts its pointer arguments are non-NULL (where the spec says so).
- [x] Every function that can fail leaves the buffer valid and unchanged on failure.
- [x] The header documents ownership (who frees what) and the "`src` must not point into the buffer" rule, in a comment block at the top.
- [x] `buffer.h` has include guards and includes `<stddef.h>` itself.
- [x] `buffer.c` includes `buffer.h` first.
- [x] No unused includes, no compiler warnings, no `%lu` for `size_t` (use `%zu`).
- [x] The invariants (`len <= cap`, `data == NULL` iff `cap == 0`) hold after every operation. Consider a `static void check_invariants(const struct buffer *b)` helper that `assert`s them, called at the end of each function in Debug builds.

---

## 5. Tests (`tests/test_buffer.c`)

Write each as its own small function (`static void test_xxx(void)`) and call them all from `main`. Print one line per test as it passes.

### Basics

- [x] **init and free:** after `buf_init`, assert `len == 0`, `cap == BUF_INITIAL_CAP`, `data != NULL`. After `buf_free`, assert `data == NULL`, `len == 0`, `cap == 0`.
- [x] **double free:** call `buf_free` twice in a row. Must be safe.
- [x] **append small:** append `"hello"` (5 bytes), assert `len == 5` and `memcmp(b.data, "hello", 5) == 0`.
- [x] **append twice:** append `"hello"` then `" world"`, assert the contents are `"hello world"`.
- [x] **append nothing:** `buf_append(&b, NULL, 0)` returns `0` and `len` is unchanged.

### Growth

- [x] **grow past the initial capacity:** append 1000 bytes one at a time (one-byte appends), then assert `len == 1000`, `cap >= len`, and every byte is as written.
- [x] **growth is geometric:** append 100000 single bytes while counting how many times `cap` changed. Assert it changed fewer than 20 times.
- [x] **big single append:** append a 10000-byte block in one call to a fresh buffer. Assert `len == 10000` and the content matches.
- [x] **reserve:** `buf_reserve(&b, 500)` on a fresh buffer. Assert `cap - len >= 500` and `len` is still 0. Calling it again with a smaller value changes nothing.

### Binary safety

- [x] **embedded zeros:** append the 5 bytes `{'a', 0, 'b', 0, 'c'}`. Assert `len == 5` and that `data[1] == 0` and `data[2] == 'b'`. Nothing may stop at the zero byte.

### Clear and reuse

- [x] **clear keeps the allocation:** after appending, save `cap` and `data`, call `buf_clear`, then assert `len == 0` and `cap` is unchanged. Append again and verify the new contents.

### Consume

- [x] **consume part:** buffer `"hello world"`, `buf_consume(&b, 6)` leaves `"world"` with `len == 5`.
- [x] **consume zero:** unchanged.
- [x] **consume everything:** `len == 0`, `cap` unchanged.
- [x] **consume then append:** after consuming, appended data lands right after the remaining bytes.

### Failure paths

- [x] **overflow:** `buf_reserve(&b, SIZE_MAX)` returns `-1`, and the buffer is unchanged (same `data`, `len`, `cap`). Also `buf_append` with `n = SIZE_MAX` when `len > 0` must return `-1` and change nothing. (Pass any valid pointer as `src`: the overflow check happens before it is read.)
- [x] Note: don't test with a large-but-valid size like `SIZE_MAX / 2`. ASan's allocator aborts on absurd allocation sizes instead of returning `NULL`, so the test would crash instead of exercising your failure path.

### Whole-suite requirement

- [x] All tests pass under Debug with ASan and UBSan, with **zero leaks** reported (every test frees its buffer).

---

## 6. Order of work

1. Restructure the repo and CMake (section 1). Get `cstore` and an empty `test_buffer` building.
2. Write `buffer.h` with the full API and comments, before writing any `.c`.
3. Write `test_buffer.c` for `init`, `free`, `append` first. Watch them fail (linker errors count), then implement.
4. Add `reserve` and the growth tests.
5. Add `clear`, `consume`, `append_cstr`.
6. Add the failure-path tests.
7. Commit.

---

## 7. Questions

**1. Why does the module store `unsigned char *` rather than `char *`? What problems could `char` cause with arbitrary bytes?**

> unsigned char do not become negative, so things like comparisons don't break. it's also better for raw bytes

**2. Why use `memmove` in `buf_consume` but `memcpy` in `buf_append`?**

> buf_consume moves bytes inside a single allocation, so it uses memmove to not corrupt the data. buf_append copy bytes from an allocation to another, so it uses memcpy. memcpy with overlapping regions is undefined behaviour.

**3. `buf_append` must not be given a `src` pointing inside the buffer's own `data`. Walk through exactly what goes wrong, step by step, if `buf_reserve` triggers a `realloc` in that case.**

> because during realloc, it's possible the allocation is moved to a new address. the src pointer would then be dangling and pointing to unallocated memory, and appending this unallocated memory is undefined behaviour.

**4. Why check `extra > SIZE_MAX - b->len` instead of `b->len + extra < b->len`, or just computing `b->len + extra` and checking the result? Is unsigned overflow undefined behavior in C? What about signed overflow?**

> an unsigned overflow is defined, it will wrap around. we don't want that to happen, so we check if there is enough room before performing the addition. this way, it won't wrap around. signed overflow is undefined.

**5. Why is it safe for `buf_clear` to keep the allocation, and why might a server want that?**

> it's safe because the data is logically empty, it will just be overwritten. it's also faster to do that then freeing the memory and allocating memory again. in a buffer like this, there would be lots of allocation calls. if the kept allocation is really big, we can shrink to fit

**6. The struct is owned by the caller but `data` is owned by the buffer. Give one bug that results if a caller copies a `struct buffer` by value (`struct buffer b2 = b1;`) and then calls `buf_free` on both.**

> the pointer of both buffers point to the same memory. freeing the first buffer unallocates that memory, and set b1.data to NULL. but b2.data still has a value to that now unallocated memory. so it's a double free, which is undefined behaviour.

**7. Why is it better for the tests to live in a separate executable linked against a library, rather than inside `main.c`?**

> the tests are not part of the application, and they don't need to ship with it. they also have a different entry point. using the module's libraries help to test the API in a "does it do what it is supposed to" kind of way. also, there can be only 1 main per executable

---

## 8. Stretch (optional)

- **Self-append safe:** make `buf_append` safe even when `src` points inside the buffer (hint: compute the offset of `src` relative to `data` before reserving, and recompute the pointer afterwards). Then update the header comment and add a test.
- **`buf_shrink_to_fit`:** `realloc` down to `len` (minimum `BUF_INITIAL_CAP`), keeping the invariants.
- **A `bytes` view struct:** `struct bytes { const unsigned char *ptr; size_t len; };` for a read-only (pointer, length) pair. The hash table will want it for keys and values.

## Done when

- [x] The repo has the structure in section 1, builds in Debug, and `ctest` passes.
- [x] All requirements in section 4 are met.
- [x] All tests in section 5 are written and passing, with a clean ASan/UBSan run.
- [x] Questions are answered in your own words.
- [x] Everything is committed to git.

When you are done, share `buffer.h`, `buffer.c`, `test_buffer.c`, `CMakeLists.txt` and this file, and I will review them the same way as before. After this comes the hash table.