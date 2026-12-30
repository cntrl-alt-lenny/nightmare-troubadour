#include "../game/save_io.h"
#include <nitro/mi.h>
#include "../game/save.h"

extern int OS_GetLockID(void);
extern void func_02008fd4(void);
extern int func_0205138c(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void func_0204689c(u16 lock_id);

int func_0200809c(void) {
    int result = 0;
    int lock_id;

    MI_CpuFill8(&gSave, 0, sizeof(gSave));
    if (CARD_IsEnabled()) {
        lock_id = OS_GetLockID();
        if (lock_id != -3) {
            Cartridge_LockBackup(lock_id);
            MI_CpuFill8(&data_0209567c, 0, sizeof(data_0209567c));
            func_02008fd4();
            result = func_0205138c(0, &data_0209567c, sizeof(data_0209567c), 0, 0, 0);
            Cartridge_UnlockBackup(lock_id);
            func_0204689c(lock_id);
        }
    }
    return result;
}
