/* Each wait queue is a 16-bit mask. func_02048ec4 clears them separately. */
#ifndef NITRO_OS_MESSAGE_H_
#define NITRO_OS_MESSAGE_H_

#include <nitro/os_thread_queue.h>
#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* OSMessageQueue — blocking producer/consumer message ring, 20 bytes. */
typedef struct OSMessageQueue {
    OSThreadQueue sendQueue;   /* +0x00: senders block here when full */
    OSThreadQueue recvQueue;   /* +0x02: receivers block here when empty */
    void        **slots;       /* +0x04: ring buffer of message pointers */
    s32           capacity;    /* +0x08: ring capacity */
    s32           first;       /* +0x0c: ring read index */
    s32           used;        /* +0x10: current queued-message count */
} OSMessageQueue;

#ifdef __cplusplus
}
#endif

#endif /* NITRO_OS_MESSAGE_H_ */
