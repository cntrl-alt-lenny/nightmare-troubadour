/* nitro/os_lock.h: numbers for the locks.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_OS_LOCK_H_
#define NITRO_OS_LOCK_H_

#ifdef __cplusplus
extern "C" {
#endif

/* A lock in memory. Evidence: OSi_DoTryLockByWord and OSi_DoUnlockByWord. */
typedef struct OSLockWord {
    unsigned int word;    /* 0 when free, else the number that was swapped in last */
    unsigned short owner; /* 0x04: the holder's number, written after the lock was taken */
    unsigned short unk06;
} OSLockWord;

/* A free number from 0x40 on, or -3 when none is left. */
int OS_GetLockID(void);

#ifdef __cplusplus
}
#endif

#endif
