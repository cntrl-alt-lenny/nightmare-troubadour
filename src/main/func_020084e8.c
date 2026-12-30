typedef void (*SceneStep)(void);

extern int OS_GetLockID(void);
/* The caller narrows the ID to 16 bits before both calls. */
extern void Cartridge_LockBackup(unsigned short lock_id);
extern void Cartridge_UnlockBackup(unsigned short lock_id);
extern int func_02051f70(int type);
extern int func_02008274(void);
extern void Scene_SetFunction(SceneStep scene);
extern int func_020081ac(void);
extern int func_02008030(void);
extern void func_02008568(void);
extern int func_0201e4f8(void);

void func_020084e8(void) {
    int lock_id = OS_GetLockID();

    Cartridge_LockBackup(lock_id);
    func_02051f70(0xd01);
    Cartridge_UnlockBackup(lock_id);
    if (!func_02008274()) {
        Scene_SetFunction((SceneStep)func_0201e4f8);
    }
    if (func_020081ac()) {
        if (!func_02008030()) {
            Scene_SetFunction((SceneStep)func_0201e4f8);
        }
    } else {
        func_02008568();
    }
}
