#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"

extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int func_ov020_021d4e00(Ov020Effect *effect, int battleSide);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveNegateAndDestroyAcrossAreas(Ov020Effect *effect, Ov020Effect *previous) {
    u32 packed;
    int kind;

    if (previous == 0) {
        return 0;
    }
    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;
    packed = Ov020_FindCard(previous->copy);
    if (previous->slot <= 10) {
        Ov020_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
    }
    kind = ((u16)packed >> 8) & 0xff;
    if ((u8)kind <= 10) {
        if ((u16)(packed >> 16) != 0) {
            func_ov020_021d4e00(effect,
                    gOv020_Battle.other == previous->player && gOv020_Battle.otherSlot == previous->slot);
        } else {
            Ov020_DestroySlot(effect, previous->player, previous->slot);
        }
    } else if ((u8)kind == 11) {
        int side = previous->player;
        int index = (packed >> 16) & 0xffff;
        Ov020Player *row = &gOv020_Duel.players[side & 1];

        Ov020_DestroyHandCard(side, (u16)index, &row->hand[(u16)index], side != effect->player);
    }
    return 0;
}
