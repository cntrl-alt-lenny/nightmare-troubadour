#include <nitro/shared_work.h>
#include "game/types.h"
#include "game/memory_clear.h"

#define REG_EXMEMCNT (*(volatile u16 *)0x04000204)

extern int data_021b2dc4;
extern int Os_LockWord(int id, OSLockWord *lock, void (*callback)(void));
extern int Os_UnlockWord(int id, struct OSLockWord *lock, void (*callback)(void));
extern void func_02047574(void);

void func_020477ec(void) {
    OSLockWord *shared = INIT_LOCK;

    if (data_021b2dc4 != 0) {
        return;
    }
    data_021b2dc4 = 1;
    shared->word = 0;
    Os_LockWord(0x7e, shared, 0);
    while (((const volatile OSLockWord *)shared)->unk06 != 0) {
        func_02047574();
    }
    ARM9_FREE_LOCK_IDS[0] = 0xffffffff;
    ARM9_FREE_LOCK_IDS[1] = 0xffff0000;
    MI_CpuClear32(BUS_LOCKS, 5 * sizeof(OSLockWord));
    REG_EXMEMCNT |= 0x800;
    REG_EXMEMCNT |= 0x80;
    Os_UnlockWord(0x7e, shared, 0);
    Os_LockWord(0x7f, shared, 0);
}
