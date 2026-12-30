#ifndef GAME_THREAD_STATE_H_
#define GAME_THREAD_STATE_H_

typedef struct OSThread OSThread;

/* The scheduler's state, gOsThreadInfo. Evidence: OSi_RescheduleThread. */
typedef struct OSThreadInfo {
    unsigned short unk00;
    char unk02[2];
    unsigned short unk04;
    char unk06[2];
    OSThread *current; /* 0x08 */
    OSThread *list;    /* 0x0c: the first that can run is next, OS_SelectThread */
    void (*onSwitch)(OSThread *from, OSThread *to);
    OSThread *threads[16]; /* 0x14 */
} OSThreadInfo;

extern OSThreadInfo gOsThreadInfo;

extern OSThread gOsIdleThread;

#endif /* GAME_THREAD_STATE_H_ */
