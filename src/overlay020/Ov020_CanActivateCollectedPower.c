typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bfe00(int player, int slot, int cardId);

int Ov020_CanActivateCollectedPower(void) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (func_ov020_021bfe00(player, slot, func_ov020_021ca8b8(player, slot)->unk0)) {
                return 1;
            }
        }
    }
    return 0;
}
