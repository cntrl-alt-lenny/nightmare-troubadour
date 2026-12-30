/*
 * nitro/types.h — primitive typedefs used across the NitroSDK.
 *
 * These names are load-bearing: the rest of libs/nitro/ and eventually
 * most of src/ will rely on exactly `u32`, `s16`, `vu32`, `BOOL`, etc.,
 * because that's what the NitroSDK does. Changing them later would mean
 * editing every decomp'd file.
 */

#ifndef NITRO_TYPES_H_
#define NITRO_TYPES_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Fixed-width integers — match NitroSDK naming, not stdint.h. */
typedef unsigned char       u8;
typedef unsigned short      u16;
typedef unsigned long       u32;
typedef unsigned long long  u64;

typedef signed char         s8;
typedef signed short        s16;
typedef signed long         s32;
typedef signed long long    s64;

/* Volatile variants, for memory-mapped I/O registers. */
typedef volatile u8         vu8;
typedef volatile u32        vu32;

typedef s32                 fx32;   /* 1.19.12 */
typedef s64                 fx64;   /* 1.51.12 */

/* Classic Windows-style BOOL — NitroSDK headers use this verbatim. */
typedef int                 BOOL;

#ifndef TRUE
#define TRUE  1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

#ifdef __cplusplus
}
#endif

#endif /* NITRO_TYPES_H_ */
