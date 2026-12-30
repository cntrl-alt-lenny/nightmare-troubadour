typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OSThread OSThread;

extern u16 data_021ab708;
extern OSThread data_021ab860;
extern void func_02030a18(void *arg);
extern void func_020486d8(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
extern void OS_WakeupThreadDirect(void *thread);

OSThread *func_0202d4a4(char *stack, int size, int priority) {
    data_021ab708 |= 2;
    func_020486d8(&data_021ab860, func_02030a18, 0, stack + size, size, priority);
    OS_WakeupThreadDirect(&data_021ab860);
    return &data_021ab860;
}
