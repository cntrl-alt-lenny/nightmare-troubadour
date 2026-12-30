#include "../game/save_io.h"
#include <nitro/os_cache.h>
#include "../game/named_deck.h"

extern void func_020484c8(const void *start, unsigned int size);

extern int data_02095678;

extern int OS_GetLockID(void);
extern int func_0205145c(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern int func_0205138c(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void func_0204689c(u16 lockId);

int func_02007a28(int index, NamedDeck *entry) {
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
            func_020484c8(header, 8);
            func_020484c8(entry, sizeof(NamedDeck));
            data_02095678 |= !func_0205145c(address, header, 8, 0, 0, 0);
            if (data_02095678 == 0 && header[0] == 0x59475243) {
                data_02095678 |= !func_0205145c(address + 8, entry, sizeof(NamedDeck), 0, 0, 0);
                if (data_02095678 == 0) {
                    if (entry->name[0] && entry->deck.count <= 80 &&
                        entry->deck.fusionCount <= 15 && entry->deck.sideCount <= 15 &&
                        header[1] == func_02008f98(entry, sizeof(NamedDeck))) {
                        result = 1;
                    } else {
                        zero = 0;
                        func_0205138c(address, &zero, 4, 0, 0, 0);
                    }
                }
            }
            Cartridge_UnlockBackup(lock);
            func_0204689c(lock);
        }
    }
    return result;
}
