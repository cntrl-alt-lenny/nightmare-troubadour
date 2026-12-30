typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char unk0[8];
    u16 unk8 : 8;
    u16 unk9 : 1;
} Unk02096f9c;

typedef struct {
    char unk0[0xc94];
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;
extern Unk02096f9c data_02096f9c;

extern void MI_CpuFill8(void *dst, u8 value, u32 size);
extern int CARD_IsEnabled(void);
extern int OS_GetLockID(void);
extern void Cartridge_LockBackup(u16 lock_id);
extern void func_02009190(void);
extern int func_02052058(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void Cartridge_UnlockBackup(u16 lock_id);
extern void func_02047544(u16 lock_id);

int func_020081c4(void) {
    int result = 0;
    int lock_id;

    MI_CpuFill8(&data_02096fa8, 0, sizeof(data_02096fa8));
    if (CARD_IsEnabled()) {
        lock_id = OS_GetLockID();
        if (lock_id != -3) {
            Cartridge_LockBackup(lock_id);
            MI_CpuFill8(&data_02096f9c, 0, 12);
            func_02009190();
            result = func_02052058(0, &data_02096f9c, 12, 0, 0, 0);
            Cartridge_UnlockBackup(lock_id);
            func_02047544(lock_id);
        }
    }
    return result;
}
