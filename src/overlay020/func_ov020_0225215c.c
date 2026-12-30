typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);

int func_ov020_0225215c(Ov020Effect *effect) {
    int i;

    if (effect->slot >= 5) {
        if (effect->player == (Ov020_GetEquippedSlot(effect->player, effect->slot) & 0xff)) {
            return 0;
        }
    } else {
        for (i = 0; i <= 10; i++) {
            if (func_ov020_021bcb5c(effect->player, effect->slot, effect->player, i) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
