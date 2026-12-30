#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c7b34(int player);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern u32 Ov020_FindCard(u32 copy);
extern void func_ov020_021d25f0(int player, Ov020CardWord *card, int opposing);

int Ov020_ResolveRemoveGraveTargets(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;
    int fromField = Ov020_SlotHasEffect(effect->player, 11, 0x14a0);

    if (effect->effectNegated) {
        return 0;
    }
    if (func_ov020_021c7b34(effect->player) == 0) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.targetIndex = 0;
    case 0x7f:
        if (gOv020_Chain.targetIndex < effect->choiceCount) {
            if (fromField != 0) {
                if (Ov020_IsTargetStillThere(effect, gOv020_Chain.targetIndex, &location) != 0) {
                    Ov020_RemoveSlotFromPlay(effect, (u8)location, (u8)((u16)location >> 8), 0);
                }
            } else {
                u32 found = Ov020_FindCard(
                        effect->targets[effect->choiceCount - 1 - gOv020_Chain.targetIndex]);
                int area = ((u16)found >> 8) & 0xff;

                if ((u8)area == 14) {
                    Ov020CardWord *card = Ov020_GetCardWord((u8)found, (u8)area, (u16)(found >> 16));

                    func_ov020_021d25f0(card->player, card, effect->player != card->player);
                }
            }
            gOv020_Chain.targetIndex++;
            return 0x7f;
        }
        return 0;
    }
    return 0;
}
