typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
    char pad8[0xc8c];
} Struct_02096fa8;

extern int data_02096f98;
extern Struct_02096fa8 data_02096fa8;

extern int func_020081ac(void);
extern void func_02008568(void);
extern int CARD_IsEnabled(void);
extern int OS_GetLockID(void);
extern void Cartridge_LockBackup(u16 lock_id);
extern int func_02052128(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void func_0204ae18(const void *src, void *dst);
extern void Cartridge_UnlockBackup(u16 lock_id);
extern void func_02047544(u16 lockId);
extern void func_02007e64(void);
extern int func_020085dc(void);

int func_02008030(void) {
    int lock;
    u8 buffer[sizeof(Struct_02096fa8)];
    u32 size;

    if (func_020081ac() == 0) {
        func_02008568();
        return 1;
    }
    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != -3) {
            Cartridge_LockBackup(lock);
            data_02096f98 |= !func_02052128(0xc, &size, sizeof(size), 0, 0, 0);
            if (data_02096f98 == 0) {
                if (size == sizeof(data_02096fa8)) {
                    data_02096f98 |= !func_02052128(0x14, &data_02096fa8, size, 0, 0, 0);
                } else {
                    data_02096f98 |= !func_02052128(0x14, buffer, size, 0, 0, 0);
                    func_0204ae18(buffer, &data_02096fa8);
                }
            }
            Cartridge_UnlockBackup(lock);
            func_02047544(lock);
            func_02007e64();
        }
    }
    data_02096fa8.unk4_0 = func_020085dc();
    return data_02096f98 == 0;
}
