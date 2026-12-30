#include "game/ov020_chain_state.h"

extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov020_ResolveSummonFilteredDeckChoice(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveLastWill(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category != 2) {
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
        Ov020_ShowPrompt(effect->player, 0xa2);
        return 0;
    }
    if (gOv020_Chain.resolveResult == 0x80) {
        Ov020_QueueRemoveSlotEffect(effect->player, 0xb, effect->id, 0);
    }
    return Ov020_ResolveSummonFilteredDeckChoice(effect, previous);
}
