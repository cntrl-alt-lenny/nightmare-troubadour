#ifndef NITRO_OS_THREAD_QUEUE_H_
#define NITRO_OS_THREAD_QUEUE_H_

typedef struct OSThread OSThread;

/* Threads that wait for something: one bit for each thread's id. Evidence: OS_SleepThread sets the bit,
 * OS_WakeupThread wakes every thread whose bit is set. */
typedef struct OSThreadQueue {
    unsigned short waiting;
} OSThreadQueue;

#endif
