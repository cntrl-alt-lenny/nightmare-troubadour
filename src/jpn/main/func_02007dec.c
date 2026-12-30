#include "../game/save_io.h"
#include "../game/save.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 unk8[sizeof(Save)];
} PackedSave;

extern void Scene_RecordCurrent(void);
extern void func_02007d3c(void);
extern u32 func_0204a4f0(const u8 *src, u32 size, u8 *dst);
extern int OS_GetLockID(void);
extern int func_0205145c(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern int func_0205138c(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void func_02008fd4(void);
extern void func_0204689c(u16 lockId);

int func_02007dec(void) {
    int lock;
    int result = 0;
    void *data;
    u32 size;
    PackedSave block;
    u32 oldSize;

    Scene_RecordCurrent();
    func_02007d3c();
    gSave.unk00 = 0x59474454;
    data = block.unk8;
    size = func_0204a4f0(gSave.bytes, sizeof(gSave), data);
    if (size == 0) {
        size = sizeof(gSave);
        data = &gSave;
    }
    block.unk0 = size;
    block.unk4 = func_02008f98(data, size);
    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != -3) {
            Cartridge_LockBackup(lock);
            result = func_0205145c(0xc, &oldSize, sizeof(oldSize), 0, 0, 0);
            if (result != 0) {
                result = func_0205138c(0xc, &block, size + 8, 0, 0, 0);
                if (result != 0) {
                    func_02008fd4();
                    data_0209567c.unk9 = 1;
                    result = func_0205138c(0, &data_0209567c, sizeof(data_0209567c), 0, 0, 0);
                }
            }
            Cartridge_UnlockBackup(lock);
            func_0204689c(lock);
        }
    }
    return result;
}
