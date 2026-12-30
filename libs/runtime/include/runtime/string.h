/* runtime/string.h: memory and text functions of the C library.
 * Those that compare text are in runtime/string_compare.h.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef RUNTIME_STRING_H_
#define RUNTIME_STRING_H_

#ifdef __cplusplus
extern "C" {
#endif

void *memcpy(void *dst, const void *src, unsigned int size);
void *memset(void *dst, int value, unsigned int size);
int memcmp(const void *left, const void *right, unsigned int count);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);

/* Built into the compiler, which knows it with exactly these types: a copy of constant size, written
 * out in place. The games have no such function. */
void *__memcpy(void *dst, void *src, unsigned long size);

#ifdef __cplusplus
}
#endif

#endif
