#include "../game/save_io.h"
#include "../game/save.h"

typedef struct {
    u32 size;
    u32 checksum;
} SaveHeader;

extern int data_02095678;
extern const char data_020670f8[];

extern int OS_GetLockID(void);
extern int func_0205145c(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern int strncmp(const unsigned char *left, const unsigned char *right, u32 count);
extern void func_0204a194(const void *src, void *dst);
extern void func_0204689c(u16 lock_id);
extern int func_0200809c(void);

int func_0200814c(void) {
    int reset = 0;
    int lock_id;
    u32 size;
    Save data;
    Save packed;
    SaveHeader header;

    if (CARD_IsEnabled()) {
        lock_id = OS_GetLockID();
        if (lock_id != -3) {
            Cartridge_LockBackup(lock_id);
            data_02095678 |= !func_0205145c(0, &data_0209567c, sizeof(data_0209567c), 0, 0, 0);
            if (!data_02095678) {
                if (strncmp((const u8 *)data_0209567c.unk0, (const u8 *)data_020670f8, 8) == 0 && (u8)((data_0209567c.unk8 & 0xf0) >> 4) == 1) {
                    if (data_0209567c.unk9) {
                        data_0209567c.unk9 = 0;
                        data_02095678 |= !func_0205145c(12, &header, 8, 0, 0, 0);
                        if (!data_02095678) {
                            size = header.size;
                            if (size <= sizeof(Save)) {
                                if (size == sizeof(Save)) {
                                    data_02095678 |= !func_0205145c(0x14, &data, size, 0, 0, 0);
                                    if (header.checksum == func_02008f98(&data, size)) {
                                        if (data.unk00 == 0x59474454) {
                                            data_0209567c.unk9 = 1;
                                        }
                                    }
                                } else {
                                    data_02095678 |= !func_0205145c(0x14, &packed, size, 0, 0, 0);
                                    if (header.checksum == func_02008f98(&packed, size)) {
                                        func_0204a194(&packed, &data);
                                        if (data.unk00 == 0x59474454) {
                                            data_0209567c.unk9 = 1;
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
            func_0204689c(lock_id);
        }
    }
    if (reset) {
        func_0200809c();
    }
    return data_02095678 == 0;
}
