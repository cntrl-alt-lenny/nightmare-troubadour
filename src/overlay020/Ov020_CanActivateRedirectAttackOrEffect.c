typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    int player;
    int other;
    int direct;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;

extern int func_ov020_021beba8(Ov020Effect *effect);
extern int Card_IsMonster(int id);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_IsAlternateEffectTarget(Ov020Effect *effect, int player, int slot);

int Ov020_CanActivateRedirectAttackOrEffect(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    if (previous != 0 && func_ov020_021beba8(previous) != 0 &&
            effect->player != (previous->player ^ previous->swapPlayer) &&
            Card_IsMonster(previous->id) == 0 &&
            effect->player == (u8)Ov020_GetTargetSlot(previous, 0)) {
        int location = Ov020_GetTargetSlot(previous, 0);
        u8 slot = (u8)((u16)location >> 8);

        if (slot <= 4) {
            for (i = 0; i < 5; i++) {
                if (func_ov020_021c0274(effect->player, i) != 0 &&
                        Ov020_IsAlternateEffectTarget(previous, effect->player, i) != 0) {
                    return 2;
                }
            }
        }
    }
    if ((effect->event == 0x12 || effect->event == 0x13) && gOv020_Battle.direct == 0 &&
            gOv020_Battle.player != effect->player && gOv020_Battle.other == effect->player) {
        return 1;
    }
    return 0;
}
