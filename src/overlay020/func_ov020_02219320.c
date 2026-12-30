typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

extern int Ov020_IsZoneFreeIncludingBattle(int player, int slot);

int func_ov020_02219320(Ov020Effect *effect, int player, int slot) {
    int i;

    if (player == effect->player) {
        return 0;
    }
    if (slot > 4) {
        return 0;
    }
    if (Ov020_IsZoneFreeIncludingBattle(player, slot) == 0) {
        return 0;
    }
    for (i = 0; i < effect->choiceCount; i++) {
        if ((u16)((u8)player | ((u8)slot << 8)) == effect->targets[i]) {
            return 0;
        }
    }
    return 1;
}
