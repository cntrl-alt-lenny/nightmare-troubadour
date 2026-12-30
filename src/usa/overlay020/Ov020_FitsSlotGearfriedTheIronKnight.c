#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_slot_stats.h"

int Ov020_FitsSlotGearfriedTheIronKnight(Ov020Effect *effect, int player, int idx) {
    int loc;
    int result;
    if (Ov020_GetSlot(player, idx)->card.id == 0) return 0;
    if (Ov020_GetSlot(player, idx)->faceUp == 0) return 0;
    if (idx < 5) return 0;
    if (Ov020_CanEffectDestroySlot(effect, player, idx, 0) == 0) return 0;
    loc = (u16)effect->value;
    if (player != (loc & 0xff)) return 0;
    if (idx != ((loc >> 8) & 0xff)) return 0;
    result = func_ov020_021bbe44(effect->copy);
    if (result < 0) return 0;
    return Ov020_HasAttachmentFromSlot(player, idx, result & 0xff, ((unsigned short)result >> 8) & 0xff) != 0;
}
