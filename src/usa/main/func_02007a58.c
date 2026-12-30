#include "../game/save_io.h"
#include <nitro/os_cache.h>
#include "../game/named_deck.h"

extern void func_02048508(const void *start, unsigned int size);

extern int data_020956d8;

extern int OS_GetLockID(void);
extern int func_0205149c(unsigned int source, void *dest, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern int func_020513cc(unsigned int dest, const void *source, unsigned int length, void (*callback)(void *argument), void *argument, int async);
extern void func_020468dc(u16 lockId);

int func_02007a58(int index, NamedDeck *entry) {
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
            func_02048508(header, 8);
            func_02048508(entry, sizeof(NamedDeck));
            data_020956d8 |= !func_0205149c(address, header, 8, 0, 0, 0);
            if (data_020956d8 == 0 && header[0] == 0x59475243) {
                data_020956d8 |= !func_0205149c(address + 8, entry, sizeof(NamedDeck), 0, 0, 0);
                if (data_020956d8 == 0) {
                    if (entry->name[0] && entry->deck.count <= 80 &&
                        entry->deck.fusionCount <= 15 && entry->deck.sideCount <= 15 &&
                        header[1] == func_02008fcc(entry, sizeof(NamedDeck))) {
                        result = 1;
                    } else {
                        zero = 0;
                        func_020513cc(address, &zero, 4, 0, 0, 0);
                    }
                }
            }
            Cartridge_UnlockBackup(lock);
            func_020468dc(lock);
        }
    }
    return result;
}
