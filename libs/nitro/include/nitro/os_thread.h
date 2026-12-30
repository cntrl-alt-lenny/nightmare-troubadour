/* nitro/os_thread.h: threads, their queues and mutexes, as far as our code uses them.
 *
 * Worked out from this game's own code: offsets from the matched functions named below, sizes from
 * the distance between neighbouring objects in config/eur/arm9/symbols.txt. */
#ifndef NITRO_OS_THREAD_H_
#define NITRO_OS_THREAD_H_

#include <nitro/types.h>

#include <nitro/os_thread_queue.h>

typedef struct OSMutex OSMutex;

/* The mutexes that a thread holds, 8 bytes. Evidence: OSi_EnqueueTail adds at the tail. */
typedef struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
} OSMutexQueue;

/* Evidence: OS_LockMutex locks and OS_UnlockMutex unlocks. */
struct OSMutex {
    OSThreadQueue waiting; /* 0x00 */
    OSThread *thread;      /* 0x04: the owner, NULL when free */
    s32 count;             /* 0x08: how often the owner has locked it */
    OSMutex *prev;         /* 0x0c: in the owner's list */
    OSMutex *next;         /* 0x10 */
};

struct OSThread {
    u32 unk0;
    void *unk4;
    char pad8[0x34];
    void (*unk3c)(void);
    char pad40[0x24];
    u32 state;
    OSThread *nextInList; /* 0x68: OS_SelectThread walks it */
    u32 unk6c;
    u32 priority;         /* 0x70: queues are sorted by it, the lowest number first */
    u32 unk74;
    OSMutex *wantedMutex; /* 0x78: set by OS_LockMutex while it waits */
    OSMutexQueue mutexes; /* 0x7c: the mutexes it holds */
    u32 *unk84, *unk88;
    int unk8c;
    OSThreadQueue joinQueue; /* 0x90 */
}; /* 0x94 bytes, from gOsIdleThread to the next label and within CardService */

#define OS_THREAD_READY 1

#endif
