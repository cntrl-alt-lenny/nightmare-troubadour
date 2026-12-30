typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
    char pad8[0xc8c];
} Struct_02096fa8;

typedef struct {
    char unk0[8];
    u16 unk8 : 8;
    u16 unk9 : 1;
} Unk02096f9c;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 unk8[sizeof(Struct_02096fa8)];
} SaveBlock;

extern Struct_02096fa8 data_02096fa8;
extern Unk02096f9c data_02096f9c;

extern void func_0200a0a0(void);
extern void func_02007e48(void);
extern u32 func_0204b174(const void *src, u32 size, void *dst);
extern u32 func_02009154(void *data, u32 size);
extern int CARD_IsEnabled(void);
extern int OS_GetLockID(void);
extern void Cartridge_LockBackup(u16 lock_id);
extern int func_02052128(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern int func_02052058(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void func_02009190(void);
extern void Cartridge_UnlockBackup(u16 lock_id);
extern void func_02047544(u16 lockId);

int func_02007ef8(void) {
    int lock;
    int result = 0;
    void *data;
    u32 size;
    SaveBlock block;
    u32 oldSize;

    func_0200a0a0();
    func_02007e48();
    data_02096fa8.unk0 = 0x59474454;
    data = block.unk8;
    size = func_0204b174(&data_02096fa8, sizeof(data_02096fa8), data);
    if (size == 0) {
        size = sizeof(data_02096fa8);
        data = &data_02096fa8;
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
                    result = func_02052058(0, &data_02096f9c, 12, 0, 0, 0);
                }
            }
            Cartridge_UnlockBackup(lock);
            func_02047544(lock);
        }
    }
    return result;
}
