typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct {
    void (*handler)(void *);
    void *arg;
    int tag;
    char padc[0x20];
} Alarm;

typedef struct OSThread OSThread;

extern OSThread **data_021b2dcc;
extern void OS_CreateAlarm(Alarm *p);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OS_SetAlarm(Alarm *alarm, u64 delay, void (*handler)(void *), void *arg);
extern void func_02048328(void *thread);
extern void OS_SleepThread(void *queue);

/* 33514 / 64 ticks per millisecond */
void func_02048334(u32 delay) {
    Alarm alarm;
    int irq;

    OS_CreateAlarm(&alarm);
    irq = OS_DisableIrq();
    OS_SetAlarm(&alarm, (delay * 33514) >> 6, func_02048328, *data_021b2dcc);
    OS_SleepThread(0);
    OS_RestoreIrq(irq);
}
