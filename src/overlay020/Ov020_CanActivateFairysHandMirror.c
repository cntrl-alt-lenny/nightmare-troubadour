typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

extern int func_ov020_021beba8(Ov020Effect *effect);
extern u32 Card_GetType(int id);
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_IsAlternateEffectTarget(Ov020Effect *effect, int player, int slot);

int Ov020_CanActivateFairysHandMirror(Ov020Effect *effect, Ov020Effect *previous) {
    int player, slot;

    if (previous == 0) {
        return 0;
    }
    if (previous->category != 0) {
        return 0;
    }
    if (func_ov020_021beba8(previous) != 0 &&
            1 - effect->player == (previous->player ^ previous->swapPlayer)) {
        if (Card_GetType(previous->id) == 0x16) {
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot < 5; slot++) {
                    if (func_ov020_021c0274(player, slot) != 0 &&
                            Ov020_IsAlternateEffectTarget(previous, player, slot) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
