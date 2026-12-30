typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    char padc[0xdc];
} Deck;

typedef struct {
    u8 unk0;
    char unk1[0x17];
    Deck unk18;
} NamedDeck;

extern int data_02096f98;

extern int CARD_IsEnabled(void);
extern int OS_GetLockID(void);
extern void Cartridge_LockBackup(u16 lock_id);
extern void DC_FlushRange(void *start, u32 size);
extern int func_02052128(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern int func_02052058(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern u32 func_02009154(void *data, u32 size);
extern void Cartridge_UnlockBackup(u16 lock_id);
extern void func_02047544(u16 lockId);

int func_02007b34(int index, NamedDeck *entry) {
    int result = 0;
    int lock;
    u32 address;
    u32 header[2];
    int zero;

    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != -3) {
            address = index * 0x108 + 0xca8;
            Cartridge_LockBackup(lock);
            DC_FlushRange(header, 8);
            DC_FlushRange(entry, sizeof(NamedDeck));
            data_02096f98 |= !func_02052128(address, header, 8, 0, 0, 0);
            if (data_02096f98 == 0 && header[0] == 0x59475243) {
                data_02096f98 |= !func_02052128(address + 8, entry, sizeof(NamedDeck), 0, 0, 0);
                if (data_02096f98 == 0) {
                    if (entry->unk1[0] && entry->unk18.unk0 <= 80 &&
                        entry->unk18.unk8 <= 15 && entry->unk18.unk4 <= 15 &&
                        header[1] == func_02009154(entry, sizeof(NamedDeck))) {
                        result = 1;
                    } else {
                        zero = 0;
                        func_02052058(address, &zero, 4, 0, 0, 0);
                    }
                }
            }
            Cartridge_UnlockBackup(lock);
            func_02047544(lock);
        }
    }
    return result;
}
