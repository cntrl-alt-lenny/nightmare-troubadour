typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int exceptPosition);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_0223d640(int player) {
    int side;
    int slot;
    int i;

    if (Ov020_CountTributableMonstersExcept(player, -1) < 2) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_CanTribute(player, side, slot) != 0) {
                switch (func_ov020_021ca8b8(side, slot)->unk0_0) {
                case 0x13e5:
                case 0x13e7:
                    return 1;
                }
            }
        }
    }
    return 0;
}
