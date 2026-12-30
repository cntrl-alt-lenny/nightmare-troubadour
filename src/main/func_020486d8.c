#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OSThread {
    u32 unk0;
    void *unk4;
    char pad8[0x34];
    void (*unk3c)(void);
    char pad40[0x24];
    int unk64;
    struct OSThread *unk68;
    int unk6c;
    u32 unk70;
    int unk74;
    void *unk78;
    void *unk7c;
    void *unk80;
    u32 *unk84;
    u32 *unk88;
    int unk8c;
    u16 unk90;
} OSThread;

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
    thread->unk70 = prio;
    thread->unk6c = id;
    thread->unk64 = 0;
    thread->unk74 = 0;
    data_021b2dec[id] = thread;
    OSi_InsertThreadToList(thread);
    thread->unk88 = stack;
    bottom = (u32 *)((char *)stack - stackSize);
    thread->unk84 = bottom;
    thread->unk8c = 0;
    thread->unk88[-1] = 0xfddb597d;
    thread->unk84[0] = 0x7bf9dd5b;
    thread->unk90 = 0;
    func_02048a40(thread, func, (char *)stack - 4);
    thread->unk4 = arg;
    thread->unk3c = func_0204867c;
    MI_CpuClear32(bottom + 1, stackSize - 8);
    thread->unk78 = 0;
    thread->unk7c = 0;
    thread->unk80 = 0;
    OS_RestoreIrq(saved);
}
