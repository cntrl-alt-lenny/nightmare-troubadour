#include "../game/save_io.h"
#include "../game/scene.h"

extern int OS_GetLockID(void);
/* The caller narrows the ID to 16 bits before both calls. */
extern int func_020512a4(int type);
extern int func_0200814c(void);
extern int func_02008084(void);
extern int func_02007f24(void);
extern void func_02008440(void);
extern int func_0201e308(void);

void func_020083c0(void) {
    int lock_id = OS_GetLockID();

    Cartridge_LockBackup(lock_id);
    func_020512a4(0xd01);
    Cartridge_UnlockBackup(lock_id);
    if (!func_0200814c()) {
        Scene_SetFunction(func_0201e308);
    }
    if (func_02008084()) {
        if (!func_02007f24()) {
            Scene_SetFunction(func_0201e308);
        }
    } else {
        func_02008440();
    }
}
