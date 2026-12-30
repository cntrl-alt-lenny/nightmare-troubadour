#include "../game/save_io.h"
#include "../game/scene.h"

extern int OS_GetLockID(void);
/* The caller narrows the ID to 16 bits before both calls. */
extern int func_020512e4(int type);
extern int func_0200817c(void);
extern int func_020080b4(void);
extern int func_02007f54(void);
extern void func_02008470(void);
extern int func_0201e350(void);

void func_020083f0(void) {
    int lock_id = OS_GetLockID();

    Cartridge_LockBackup(lock_id);
    func_020512e4(0xd01);
    Cartridge_UnlockBackup(lock_id);
    if (!func_0200817c()) {
        Scene_SetFunction(func_0201e350);
    }
    if (func_020080b4()) {
        if (!func_02007f54()) {
            Scene_SetFunction(func_0201e350);
        }
    } else {
        func_02008470();
    }
}
