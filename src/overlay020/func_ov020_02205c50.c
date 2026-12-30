typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
} Ov020Effect;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_ReturnSlotsToHand(Ov020Effect *effect, int mask);

int func_ov020_02205c50(Ov020Effect *effect) {
    int location;
    int i;
    int mask;

    if (effect->effectNegated) {
        return 0;
    }
    mask = 0;
    for (i = 0; i < effect->targetCount && i < 2; i++) {
        if (Ov020_IsTargetStillThere(effect, i, &location) != 0) {
            int player = location & 0xff;
            int slot = ((u16)location >> 8) & 0xff;
            mask |= 1 << (slot + (player << 4));
        }
    }
    Ov020_ReturnSlotsToHand(effect, mask);
    return 0;
}
