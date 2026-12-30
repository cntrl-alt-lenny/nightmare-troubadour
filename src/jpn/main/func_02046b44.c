#include <nitro/io.h>
#include <nitro/mi.h>
#include <nitro/shared_work.h>
#include "game/types.h"

extern int data_021b0c08;
extern int Os_LockWord(int id, OSLockWord *lock, void (*callback)(void));
extern int Os_UnlockWord(int id, struct OSLockWord *lock, void (*callback)(void));
extern void func_020468cc(void);

void func_02046b44(void) {
    OSLockWord *shared = INIT_LOCK;

    if (data_021b0c08 != 0) {
        return;
    }
    data_021b0c08 = 1;
    shared->word = 0;
    Os_LockWord(0x7e, shared, 0);
    while (((const volatile OSLockWord *)shared)->unk06 != 0) {
        func_020468cc();
    }
    ARM9_FREE_LOCK_IDS[0] = 0xffffffff;
    ARM9_FREE_LOCK_IDS[1] = 0xffff0000;
    MI_CpuClear32(BUS_LOCKS, 5 * sizeof(OSLockWord));
    REG_EXMEMCNT |= 0x800;
    REG_EXMEMCNT |= 0x80;
    Os_UnlockWord(0x7e, shared, 0);
    Os_LockWord(0x7f, shared, 0);
}
