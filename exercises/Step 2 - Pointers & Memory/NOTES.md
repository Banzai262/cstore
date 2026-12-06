# Step 2: Pointers and Memory

Work through the exercises in order. Fill in the **Answer** and **Observations** sections directly in this file. Tick the checkboxes as you go.

## Memory primer

- **Stack**: local variables. Automatic: they vanish when the function returns. Never return a pointer to a local.
- **Heap**: memory you request with `malloc` and release with `free`. It lives until you free it, so you decide its lifetime and ownership becomes your problem.
- `malloc(n)` returns a pointer to `n` uninitialized bytes, or `NULL` on failure. Always check for `NULL`.
- `realloc(p, n)` resizes a block (it may move it). Assign its result to a temporary first: on failure it returns `NULL` and your original block is still alive.
- Rules: every `malloc` has exactly one `free`. Never use memory after freeing it. Never free twice. For every pointer, be able to say who owns it.

## Conventions for all exercises

- One file per exercise (`exercises/ex1_pointers.c`, etc.), each with its own `add_executable` in CMake, built in Debug with ASan.
- Each file has a `main` that calls your functions and checks results with `assert()` (`#include <assert.h>`). You may use `strcmp`/`strlen` from `<string.h>` in the tests, just not inside the functions you are writing.
- Functions that can fail to allocate return `int`: `0` on success, `-1` on failure. Functions that return a pointer return `NULL` on failure.
- Every function that allocates gets a one-line comment above it saying who frees the result.
- "Observe" sections are not code to keep. They are things to look at and write a line about here.

---

## Exercise 1: Pointer basics

- [X] Done

### `void swap_int(int *a, int *b);`

- Swaps the two ints the pointers point to, using a temporary variable.
- Test: `int x = 1, y = 2; swap_int(&x, &y);` then assert `x == 2 && y == 1`.
- Test: `swap_int(&x, &x)` must leave `x` unchanged.

### `void min_max(const int *arr, size_t n, int *out_min, int *out_max);`

- Scans the `n` elements of `arr`, writes the smallest into `*out_min` and the largest into `*out_max`. This is the C way to return two values.
- Precondition: `n >= 1`. Enforce with `assert(n > 0)` at the top.
- Tests: min first, min last, all elements equal, one-element array.

### Observe: addresses

- Declare `int arr[4] = {10, 20, 30, 40};` and `int local = 5;`. Print `&local` and `&arr[0]` to `&arr[3]` with `printf("%p\n", (void *)&arr[i]);`.

**Observations:** By how many bytes do consecutive addresses differ, and what does that equal?

> Consecutive addresses differ by 4 in this case, which is the size of an int in bytes (it's an array of int). With an array of longs, they differ by 8 bytes (the size of a long). The lone variable is on the stack near the array, but not part of it.

---

## Exercise 2: Arrays and pointer arithmetic

- [X] Done

### `long sum(const int *arr, size_t n);`

- Returns the sum of the first `n` elements, accumulating in a `long`. Write it with `arr[i]` and a `size_t i` loop.
- Tests: `n == 0` returns 0; a normal array returns the correct total.

### `long sum_ptr(const int *arr, size_t n);`

- Same behavior, but walking a pointer: `for (const int *p = arr; p < arr + n; p++) total += *p;`. Do not use `[]`.
- Assert that `sum` and `sum_ptr` agree on the same arrays.

### `void reverse(int *arr, size_t n);`

- Reverses the array in place using two indices (or pointers) moving toward each other. No second array.
- Tests: even length, odd length (middle element stays), `n == 0`, `n == 1`.
- Hint: reuse `swap_int` from Exercise 1.

### Observe: array decay

- In `main`, with `int arr[10];`, print `sizeof(arr)`. Then write `void show_size(int arr[]) { printf("%zu\n", sizeof(arr)); }` and call it.
- gcc warns about this (`-Wsizeof-array-param`), and with `-Werror` the build fails. Temporarily remove `-Werror` for this experiment, or just read the warning. The warning is the lesson.

**Observations:** Why do the two sizes differ? Why does a function taking an array also need a length parameter?

> Arrays are passed (or decayed) as a pointer to the first element in C, so the function can't know the length of the array. So when we fetch the size of the array in a function, it's actually the size of the pointer (8 bytes in this case).

---

## Exercise 3: Strings by hand

- [X] Done

C strings are `char` arrays ended by a `'\0'` byte. A string with 5 visible characters takes 6 bytes.

### `size_t my_strlen(const char *s);`

- Counts characters before the `'\0'`, not including it.
- Tests: `""` gives 0, `"hello"` gives 5.

### `void my_strcpy(char *dst, const char *src);`

- Copies `src`, including its terminating `'\0'`, into `dst`. Assumes the caller made `dst` large enough.
- Test with a stack buffer: `char buf[16]; my_strcpy(buf, "hello");` then `strcmp(buf, "hello") == 0`.
- Test the empty string: `buf[0]` is `'\0'` afterward.

### `char *my_strdup(const char *s);`

- Allocates a heap buffer of exactly `my_strlen(s) + 1` bytes, copies the string into it (reuse `my_strcpy`), and returns it. Returns `NULL` if `malloc` fails.
- Comment above it: "caller owns the result and must `free` it."
- Tests: the copy has equal content but a different address; modifying the copy (`copy[0] = 'J'`) does not change the original; copying `""` works. Free every copy.

---

## Exercise 4: A heap-allocated struct

- [X] Done

```c
struct point { int x, y; };
```

### `struct point *point_create(int x, int y);`

- Allocates one `struct point` with `malloc(sizeof(struct point))`, fills the fields, returns it. Returns `NULL` if `malloc` fails.
- Comment: "caller owns the result, free with `point_destroy`."

### `void point_destroy(struct point *p);`

- Frees the point. Calling it with `NULL` must be a safe no-op.

### `void point_translate(struct point *p, int dx, int dy);`

- Modifies a point in place. Check that the change is visible to the caller.

### Tests

- Create three points, read and modify fields through `->` (`p->x = 7`), assert the values. Destroy all three. Call `point_destroy(NULL)`.

### Observe: leaks

- Remove one `point_destroy` call and run.

**Observations:** In the LeakSanitizer report, how many bytes leaked, and which line allocated them? (Then put the call back.)

> 8 bytes leaked, it came from line 48, which is the third call of `point_create`. it's 8 bytes because a struct point leaked, which contains 2 ints (8 bytes total).

---

## Exercise 5: Growable array

- [X] Done

This is the pattern your buffer will use.

```c
struct int_vec { int *data; size_t len; size_t cap; };
```

`len` is how many elements are in use, `cap` is how many fit in the allocation.

### `int vec_init(struct int_vec *v);`

- Allocates room for 4 ints, sets `len = 0` and `cap = 4`. On `malloc` failure returns `-1` and leaves `v` harmless (`data = NULL`, `len = cap = 0`). Returns `0` on success.
- The struct itself lives wherever the caller put it (typically the stack). Only `data` is on the heap.

### `int vec_push(struct int_vec *v, int value);`

- If `len == cap`, grow to `cap * 2` with `realloc`. Use a temporary: `int *tmp = realloc(v->data, new_cap * sizeof(int)); if (!tmp) return -1;` and only then assign `v->data = tmp`. On failure the vector must be valid and unchanged.
- Then store `value` at `data[len]` and increment `len`. Return `0`.

### `int vec_get(const struct int_vec *v, size_t i);`

- Returns element `i`. Use `assert(i < v->len)` so out-of-range reads are caught immediately.

### `void vec_free(struct int_vec *v);`

- Frees `data` and resets `data = NULL`, `len = 0`, `cap = 0`. Calling it twice in a row must be safe.

### Tests

- Init, push `0..999`, assert `vec_get(&v, i) == i` for all, and `v.len == 1000`.
- Assert `v.cap == 1024` at the end, and `v.cap >= v.len` after every push.
- Call `vec_free` twice. Clean ASan run required.

---

## Exercise 6: Singly linked list of ints

- [X] Done

```c
struct node { int value; struct node *next; };
```

An empty list is a `NULL` head pointer. Functions that may change the head take a `struct node **head` (pointer to the caller's head pointer), so the caller's variable gets updated.

### `int list_push_front(struct node **head, int value);`

- Allocates a node, sets its `value`, makes its `next` the old `*head`, then sets `*head` to the new node. Returns `0`, or `-1` if `malloc` fails (list unchanged).

### `struct node *list_find(const struct node *head, int value);`

- Returns a pointer to the first node containing `value`, or `NULL`. Does not allocate or free anything. The returned pointer belongs to the list.

### `int list_remove_value(struct node **head, int value);`

- Removes the first node containing `value`, frees it, returns `1`. Returns `0` if no node matches.
- First version: keep a `prev` pointer while walking, with a special case for removing the head.
- Tests: remove from head, middle, tail; remove a missing value; remove the only element (`*head == NULL` afterward); remove from an empty list.

### `void list_free(struct node **head);`

- Frees every node and sets `*head = NULL`. Save `next` in a local *before* freeing each node, since reading a freed node is a use-after-free.

### Tests overall

- Push 1, 2, 3 and verify the order is 3, 2, 1 by walking the list. Call `list_free` on an empty list too. Clean ASan run.

### Bonus (optional)

- Rewrite `list_remove_value` with no special case for the head by walking a `struct node **cursor`, starting at `head` and advancing with `cursor = &(*cursor)->next`. When `*cursor` matches, do `*cursor = (*cursor)->next` and free the old node.

---

## Exercise 7: Break it on purpose

- [X] Done

Put these in one file, `ex7_bugs.c`, with `int main(int argc, char **argv)` selecting a case from `argv[1]` (`atoi`). Run each case separately and read the ASan report.

| # | Case | ASan error name | Line it points to |
|---|------|-----------------|-------------------|
| 1 | Double free: `malloc` a block, `free` it twice | Attempting double free |  21|
| 2 | Pointer to a local: `int *bad(void) { int x = 5; return &x; }`, then dereference the result | SEGV on unknown address| 31|
| 3 | Off-by-one string copy: allocate `strlen(s)` bytes (no `+1`) and `strcpy` into it | Heap buffer overflow| 42|
| 4 | Use a freed list node: free a node, then read `node->value` | Heap use after free on address ...| 55|

Notes for case 2: the compiler warns (`-Wreturn-local-addr`), and with `-Werror` it will not build. Read the warning, then disable `-Werror` for this file only. ASan may need `ASAN_OPTIONS=detect_stack_use_after_return=1` to catch it.

### Case 5 (on paper only): `realloc` misuse

The failure case is hard to trigger. Consider `p = realloc(p, n);`.

**Answer:** What exactly leaks if `realloc` returns `NULL`? Show the correct pattern with a temporary.

> if it returns NULL, the only way to reach the data at this address is lost. That's why we save the data in a temporary variable first, realloc, check for null, then the temporary can be dropped.

---

## Questions

**1. What is the difference between `const int *p`, `int *const p`, and `const int *const p`? Give one thing each allows and forbids.**

> first: pointer to a const int. Can change the pointer but cannot change the pointed value. Second: const pointer to an int. Can change the value but cannot change the pointer. Third: const pointer to a const int. Cannot change the value and cannot change the int.

**2. `strlen` allocates nothing, while `my_strdup` returns memory the caller must free. Who owns what in each case?**

> the caller of my_strdup owns it, and must free the memory. strlen owns nothing

**3. Why set a pointer to `NULL` after `free`? Give an example of a bug it does not prevent (hint: two pointers to the same block).**

> to prevent the pointer from being accidentally used. Does not prevent char *a = malloc(10); char *b = a; free(a); a = NULL; Setting a to NULL do nothing for b, which still points to freed memory

**4. Why does `vec_push` double the capacity instead of growing by 1? Think about how many `realloc` calls pushing 1000 items takes in each approach.**

> the number of times realloc is called is way smaller if we double the capacity each time instead of growing by one.

**5. In `vec_push`, why must the result of `realloc` go into a temporary first?**

> by doing this, we ensure that if realloc fails, the existing value is not lost or corrupted.

```
int *tmp = realloc(p, n);
if (tmp == NULL) { /* p is still valid; handle the error */ }
else { p = tmp; }
```

**6. In Exercise 6, why do `push_front` and `remove_value` take `struct node **head` while `list_find` takes `const struct node *head`?**

> because push_front and remove_value are able to modify the head variable, therefore they need a pointer to the variable (which happens to be a pointer)

---

## Done when

- [X] All asserts pass and ASan/LeakSanitizer output is clean for Exercises 1-6.
- [X] Every allocating function has an ownership comment.
- [X] Exercise 7 table is filled in.
- [X] All questions are answered in your own words.

## Suggested pacing

Exercises 1-3 in one sitting, 4-5 next, then 6, then 7. Exercise 5 is the most important one for cstore, and Exercise 6 prepares you for hash table chaining. Share your code and this file when you have finished a few exercises, and I will review them.