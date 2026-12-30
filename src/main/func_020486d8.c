#include <nitro/os_thread.h>
#include <nitro/mi.h>

typedef unsigned short u16;

extern OSThread *data_021b2dec[16];
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern int func_02048a10(void);
extern void OSi_InsertThreadToList(OSThread *thread);
extern void func_02048a40(void *thread, void (*func)(void *), void *stack);
extern void func_0204867c(void);

void func_020486d8(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize,
    u32 prio) {
    int saved = OS_DisableIrq();
    u32 *bottom;
    int id = func_02048a10();

    if (id < 0) {
        OS_RestoreIrq(saved);
        return;
    }
    thread->priority = prio;
    thread->unk6c = id;
    thread->state = 0;
    thread->unk74 = 0;
    data_021b2dec[id] = thread;
    OSi_InsertThreadToList(thread);
    thread->unk88 = stack;
    bottom = (u32 *)((char *)stack - stackSize);
    thread->unk84 = bottom;
    thread->unk8c = 0;
    thread->unk88[-1] = 0xfddb597d;
    thread->unk84[0] = 0x7bf9dd5b;
    thread->joinQueue.waiting = 0;
    func_02048a40(thread, func, (char *)stack - 4);
    thread->unk4 = arg;
    thread->unk3c = func_0204867c;
    MI_CpuClear32(bottom + 1, stackSize - 8);
    thread->wantedMutex = 0;
    thread->mutexes.head = 0;
    thread->mutexes.tail = 0;
    OS_RestoreIrq(saved);
}
