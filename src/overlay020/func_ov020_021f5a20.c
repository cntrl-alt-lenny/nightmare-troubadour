#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 : 4;
    u16 unk4_0 : 5;
    u16 copy : 8;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
/* Defined with three parameters, but r3 is set to 2 here: the call passes a fourth argument. */
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);

int func_ov020_021f5a20(Ov020EffectView *effect, Ov020EffectView *context) {
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->copyHigh * 2 +
            func_ov020_021ca8b8(effect->player, effect->slot)->copyLow) {
        return 0;
    }
    if (func_ov020_021bc208(effect->player, effect->slot, effect->id, 2) != 0) {
        return 0;
    }
    if ((func_ov020_021ca8b8(effect->player, effect->slot)->unk14 >> 22) & 1) {
        return 0;
    }
    return Ov020_CanActivateOncePerTurn((Ov020Effect *)effect, (Ov020Effect *)context);
}
