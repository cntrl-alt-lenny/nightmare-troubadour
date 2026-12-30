#include "../game/save_io.h"
#include "../game/save.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 unk8[sizeof(Save)];
} PackedSave;

extern void Scene_RecordCurrent(void);
extern void func_02007d6c(void);
extern u32 func_0204a530(const u8 *src, u32 size, u8 *dst);
extern int OS_GetLockID(void);
extern int func_0205149c(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern int func_020513cc(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void func_02009008(void);
extern void func_020468dc(u16 lockId);

int func_02007e1c(void) {
    int lock;
    int result = 0;
    void *data;
    u32 size;
    PackedSave block;
    u32 oldSize;

    Scene_RecordCurrent();
    func_02007d6c();
    gSave.unk00 = 0x59474454;
    data = block.unk8;
    size = func_0204a530(gSave.bytes, sizeof(gSave), data);
    if (size == 0) {
        size = sizeof(gSave);
        data = &gSave;
    }
    block.unk0 = size;
    block.unk4 = func_02008fcc(data, size);
    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != -3) {
            Cartridge_LockBackup(lock);
            result = func_0205149c(0xc, &oldSize, sizeof(oldSize), 0, 0, 0);
            if (result != 0) {
                result = func_020513cc(0xc, &block, size + 8, 0, 0, 0);
                if (result != 0) {
                    func_02009008();
                    data_020956dc.unk9 = 1;
                    result = func_020513cc(0, &data_020956dc, sizeof(data_020956dc), 0, 0, 0);
                }
            }
            Cartridge_UnlockBackup(lock);
            func_020468dc(lock);
        }
    }
    return result;
}
