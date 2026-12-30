#include "game/save_io.h"
#include "game/save.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 unk8[sizeof(Save)];
} PackedSave;

extern void Scene_RecordCurrent(void);
extern void func_02007e48(void);
extern u32 func_0204b174(const u8 *src, u32 size, u8 *dst);
extern int OS_GetLockID(void);
extern int func_02052128(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern int func_02052058(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void func_02009190(void);
extern void func_02047544(u16 lockId);

int func_02007ef8(void) {
    int lock;
    int result = 0;
    void *data;
    u32 size;
    PackedSave block;
    u32 oldSize;

    Scene_RecordCurrent();
    func_02007e48();
    gSave.unk00 = 0x59474454;
    data = block.unk8;
    size = func_0204b174(gSave.bytes, sizeof(gSave), data);
    if (size == 0) {
        size = sizeof(gSave);
        data = &gSave;
    }
    block.unk0 = size;
    block.unk4 = func_02009154(data, size);
    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != -3) {
            Cartridge_LockBackup(lock);
            result = func_02052128(0xc, &oldSize, sizeof(oldSize), 0, 0, 0);
            if (result != 0) {
                result = func_02052058(0xc, &block, size + 8, 0, 0, 0);
                if (result != 0) {
                    func_02009190();
                    data_02096f9c.unk9 = 1;
                    result = func_02052058(0, &data_02096f9c, sizeof(data_02096f9c), 0, 0, 0);
                }
            }
            Cartridge_UnlockBackup(lock);
            func_02047544(lock);
        }
    }
    return result;
}
