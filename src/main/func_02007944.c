typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char unk0;
    char name[0xff];
} NamedDeck;

#define RECIPE_MAGIC 0x59475243
#define RECIPE_ADDRESS(slot) ((slot) * 0x108 + 0xca8)

extern int CARD_IsEnabled(void);
extern int OS_GetLockID(void);
extern void Cartridge_LockBackup(int lock_id);
extern u32 func_02009154(const void *data, u32 size);
extern void DC_StoreRange(const void *start, u32 size);
extern int func_02052128(unsigned int source, void *dest, unsigned int length,
    void (*callback)(void *argument), void *argument, int async);
extern int func_02052058(unsigned int dest, const void *source, unsigned int length,
    void (*callback)(void *argument), void *argument, int async);
extern void Cartridge_UnlockBackup(int lock_id);
extern void func_02047544(u16 lockId);
extern void Recipe_SetAvailable(int group, int index, int available);

int func_02007944(int slot, const NamedDeck *recipe) {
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
            Cartridge_LockBackup((u16)lock);
            if (recipe->name[0] != 0) {
                header[0] = RECIPE_MAGIC;
                header[1] = func_02009154(recipe, sizeof(NamedDeck));
                DC_StoreRange(header, sizeof(header));
                DC_StoreRange(recipe, sizeof(NamedDeck));
                ok = func_02052128(12, &status, 4, 0, 0, 0);
                if (ok) {
                    ok = func_02052058(address, header, sizeof(header), 0, 0, 0);
                    if (ok) {
                        ok = func_02052058(address + 8, recipe, sizeof(NamedDeck), 0, 0, 0);
                    }
                }
            } else {
                zero = 0;
                ok = func_02052058(address, &zero, 4, 0, 0, 0);
            }
            Cartridge_UnlockBackup((u32)(u16)lock);
            func_02047544(lock);
        }
    }
    if (ok) {
        Recipe_SetAvailable(0, slot, 1);
    }
    return ok;
}
