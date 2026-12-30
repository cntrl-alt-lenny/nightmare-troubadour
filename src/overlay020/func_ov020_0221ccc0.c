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

extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);

int func_ov020_0221ccc0(Ov020Effect *effect, int player, int slot) {
    if (Ov020_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->choiceCount) {
    case 2:
        return effect->player != player;
    case 1:
        if ((u16)((u8)player | ((u8)slot << 8)) == Ov020_GetTargetSlot(effect, 0)) {
            return 0;
        }
        /* fallthrough */
    case 0:
        if (effect->player == player) {
            return 1;
        }
        break;
    }
    return 0;
}
