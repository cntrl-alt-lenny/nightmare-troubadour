/* nitro/os_format.h: the SDK's own text formatting.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_OS_FORMAT_H_
#define NITRO_OS_FORMAT_H_

#ifdef __cplusplus
extern "C" {
#endif

int OS_SPrintf(char *buffer, const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif
