#include "game/ov020_chain.h"
#include "game/ov020_choose_targets.h"
#include "game/ov020_slot_stats.h"

/* In a monster zone only a Trap Monster counts as a Spell or Trap. */
int Ov020_FitsAlternateSpellOrTrap(Ov020Effect *effect, int player, int slot) {
    if (slot < FIRST_BACK_ROW && func_ov020_021bea3c(player, slot) == 0) {
        return 0;
    }
    return Ov020_IsAlternateEffectTarget(effect, player, slot);
}
