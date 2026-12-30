#include "../game/ov020_player.h"

/* Empty parameter list: the definition names three parameters, but this caller passes a fourth (5). */
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value);
extern int Card_IsEffectMonster(int id);

int func_ov020_021bc904(int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0x1636 || id == 0x172f || id == 0x1809) {
        return Ov020_SlotHasEffectKind(player, slot, 0x1472, 5);
    }
    return Card_IsEffectMonster(id);
}
