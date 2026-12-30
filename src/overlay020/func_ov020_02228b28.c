typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_02228b28(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9b0 ^ pass;
        for (slot = 5; slot < 10; slot++) {
            if (Ov020_IsCardActiveAt(player, slot, 0x1624) &&
                Ov020_GetSlotSpellCounterCount(player, slot) == 0) {
                Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
