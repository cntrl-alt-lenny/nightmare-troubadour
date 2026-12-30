#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
} Unk_021ca8b8;

extern u32 Card_GetType(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d43d0(int player, int area, int copy);
extern int func_ov020_021d79cc(Ov020_021d79cc *effect, int player, int slot);

int Ov020_ResolveSolemnJudgment(Ov020_021d79cc *effect, Ov020_021d79cc *previous) {
    Ov020_021d79ccPart14 *summon = &effect->summon;

    if (effect->effectNegated) {
        return 0;
    }
    if (previous != 0) {
        switch (Card_GetType(previous->id)) {
        case 0x16:
        case 0x17:
            func_ov020_021d43d0(previous->player, previous->slot, previous->copy);
            previous->activationNegated = 1;
            previous->effectNegated = previous->activationNegated;
            previous->sendToGrave = previous->effectNegated;
            func_ov020_021d79cc(effect, previous->player, previous->slot);
            return 0;
        }
    }
    switch (effect->event) {
    case 0x1f:
    case 0x20:
    case 0x21:
        if (func_ov020_021ca8b8(summon->player, summon->slot)->id != 0) {
            func_ov020_021d43d0(summon->player, summon->slot, summon->copy);
            func_ov020_021d79cc(effect, summon->player, summon->slot);
        }
        break;
    }
    return 0;
}
