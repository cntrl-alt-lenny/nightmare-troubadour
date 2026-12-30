#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_resolve_summon.h"

/* After a summon the common steps return 1 and leave the monster's zone in targetIndex. Then the
 * monster gets a link to this card: kind 7 with parameter 1. */
int Ov020_ResolveNinjitsuArtOfTransformation(Ov020Effect *effect, Ov020Effect *previous) {
    if (EFFECTS.resolveResult != 1) {
        return Ov020_ResolveSummonNamedListChoice(effect, previous);
    } else {
        u32 player = effect->player;
        u8 slot = (u8)effect->slot;
        u16 source = (u16)((u8)player | (slot << 8));

        Ov020_QueueAddSlotEffect(player, EFFECTS.targetIndex, source, 0x17, 0);
        return 0;
    }
}
