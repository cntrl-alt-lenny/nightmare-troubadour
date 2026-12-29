/* nitro/os_sync.h: threads, mutexes and messages.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_OS_SYNC_H_
#define NITRO_OS_SYNC_H_

#ifdef __cplusplus
extern "C" {
#endif

/* The thread that runs waits in the queue; NULL is allowed and means no queue. */
void func_02048614(void *queue);
void func_020485a0(void *queue);
void OS_WakeupThreadDirect(void *thread);
void func_020490a0(void *mutex);
void OS_LockMutex(void *mutex);
void OS_UnlockMutex(void *mutex);
/* Bit 0 of flags: wait while the queue is full. Returns 1 when the message was stored. */
int OS_ReceiveMessage(void *queue, void *message, int flags);
/* Returns 0 when the thread is not in the list. */
void OSi_RescheduleThread(void);

#ifdef __cplusplus
}
#endif

#endif
