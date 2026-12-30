#include "../game/save_io.h"

extern int OS_GetLockID(void);
extern void DC_StoreRange(const void *start, u32 size);
extern int func_0205145c(unsigned int source, void *dest, unsigned int length,
    void (*callback)(void *argument), void *argument, int async);
extern int func_0205138c(unsigned int dest, const void *source, unsigned int length,
    void (*callback)(void *argument), void *argument, int async);
extern void func_0204689c(u16 lockId);
extern void Recipe_SetAvailable(int group, int index, int available);

int func_02007838(int slot, const NamedDeck *recipe) {
    int ok = 0;
    int lock;
    u32 address;
    u32 header[2];
    int status;
    int zero;

    if (CARD_IsEnabled()) {
        lock = OS_GetLockID();
        if (lock != -3) {
            address = RECIPE_ADDRESS(slot);
            Cartridge_LockBackup(lock);
            if (recipe->name[0] != 0) {
                header[0] = RECIPE_MAGIC;
                header[1] = func_02008f98(recipe, sizeof(NamedDeck));
                DC_StoreRange(header, sizeof(header));
                DC_StoreRange(recipe, sizeof(NamedDeck));
                ok = func_0205145c(12, &status, 4, 0, 0, 0);
                if (ok) {
                    ok = func_0205138c(address, header, sizeof(header), 0, 0, 0);
                    if (ok) {
                        ok = func_0205138c(address + 8, recipe, sizeof(NamedDeck), 0, 0, 0);
                    }
                }
            } else {
                zero = 0;
                ok = func_0205138c(address, &zero, 4, 0, 0, 0);
            }
            Cartridge_UnlockBackup(lock);
            func_0204689c(lock);
        }
    }
    if (ok) {
        Recipe_SetAvailable(0, slot, 1);
    }
    return ok;
}
