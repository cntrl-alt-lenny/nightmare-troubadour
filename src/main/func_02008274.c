typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char unk0[8];
    u16 unk8 : 8;
    u16 unk9 : 1;
} Unk02096f9c;

typedef struct {
    u32 size;
    u32 checksum;
} SaveHeader;

typedef struct {
    u32 magic;
    char unk4[0xc90];
} SaveData;

extern Unk02096f9c data_02096f9c;
extern int data_02096f98;
extern const char data_02067d78[];

extern int CARD_IsEnabled(void);
extern int OS_GetLockID(void);
extern void Cartridge_LockBackup(u16 lock_id);
extern int func_02052128(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern int strncmp(const char *left, const char *right, u32 count);
extern u32 func_02009154(void *data, u32 size);
extern void func_0204ae18(const void *src, void *dst);
extern void Cartridge_UnlockBackup(u16 lock_id);
extern void func_02047544(u16 lock_id);
extern int func_020081c4(void);

int func_02008274(void) {
    int reset = 0;
    int lock_id;
    u32 size;
    SaveData data;
    SaveData packed;
    SaveHeader header;

    if (CARD_IsEnabled()) {
        lock_id = OS_GetLockID();
        if (lock_id != -3) {
            Cartridge_LockBackup(lock_id);
            data_02096f98 |= !func_02052128(0, &data_02096f9c, 12, 0, 0, 0);
            if (!data_02096f98) {
                if (strncmp(data_02096f9c.unk0, data_02067d78, 8) == 0 && (u8)((data_02096f9c.unk8 & 0xf0) >> 4) == 1) {
                    if (data_02096f9c.unk9) {
                        data_02096f9c.unk9 = 0;
                        data_02096f98 |= !func_02052128(12, &header, 8, 0, 0, 0);
                        if (!data_02096f98) {
                            size = header.size;
                            if (size <= sizeof(SaveData)) {
                                if (size == sizeof(SaveData)) {
                                    data_02096f98 |= !func_02052128(0x14, &data, size, 0, 0, 0);
                                    if (header.checksum == func_02009154(&data, size)) {
                                        if (data.magic == 0x59474454) {
                                            data_02096f9c.unk9 = 1;
                                        }
                                    }
                                } else {
                                    data_02096f98 |= !func_02052128(0x14, &packed, size, 0, 0, 0);
                                    if (header.checksum == func_02009154(&packed, size)) {
                                        func_0204ae18(&packed, &data);
                                        if (data.magic == 0x59474454) {
                                            data_02096f9c.unk9 = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    reset = 1;
                }
            }
            Cartridge_UnlockBackup(lock_id);
            func_02047544(lock_id);
        }
    }
    if (reset) {
        func_020081c4();
    }
    return data_02096f98 == 0;
}
