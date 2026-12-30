#include "../game/save_io.h"
#include <nitro/mi.h>
#include "../game/save.h"

extern int OS_GetLockID(void);
extern void func_02009008(void);
extern int func_020513cc(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void func_020468dc(u16 lock_id);

int func_020080cc(void) {
    int result = 0;
    int lock_id;

    MI_CpuFill8(&gSave, 0, sizeof(gSave));
    if (CARD_IsEnabled()) {
        lock_id = OS_GetLockID();
        if (lock_id != -3) {
            Cartridge_LockBackup(lock_id);
            MI_CpuFill8(&data_020956dc, 0, sizeof(data_020956dc));
            func_02009008();
            result = func_020513cc(0, &data_020956dc, sizeof(data_020956dc), 0, 0, 0);
            Cartridge_UnlockBackup(lock_id);
            func_020468dc(lock_id);
        }
    }
    return result;
}
