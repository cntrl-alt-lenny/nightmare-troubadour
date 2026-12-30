typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int func_ov020_021beb44(Ov020Effect *effect);
extern u32 Card_GetType(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bea3c(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_IsAlternateEffectTarget(Ov020Effect *effect, int player, int slot);

int Ov020_CanActivateFiendsHandMirror(Ov020Effect *effect, Ov020Effect *previous) {
    int player;
    int slot;
    int saved;

    if (previous == 0) {
        return 0;
    }
    if (func_ov020_021beb44(previous) != 0 &&
            1 - effect->player == (previous->player ^ previous->swapPlayer) &&
            Card_GetType(previous->id) == 0x16 && previous->category == 0) {
        saved = func_ov020_021ca8b8(effect->player, effect->slot)->unkC;
        func_ov020_021ca8b8(effect->player, effect->slot)->unkC = 1;
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot <= 10; slot++) {
                if (slot < 5 && func_ov020_021bea3c(player, slot) == 0) {
                    continue;
                }
                if (func_ov020_021c0274(player, slot) != 0 &&
                        Ov020_IsAlternateEffectTarget(previous, player, slot) != 0) {
                    func_ov020_021ca8b8(effect->player, effect->slot)->unkC = saved;
                    return 1;
                }
            }
        }
        func_ov020_021ca8b8(effect->player, effect->slot)->unkC = saved;
    }
    return 0;
}
