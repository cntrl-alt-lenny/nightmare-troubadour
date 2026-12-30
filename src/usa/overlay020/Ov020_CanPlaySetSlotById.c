#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanPlayHandOrSetCard(Ov020Effect *effect, Ov020Effect *other);

int Ov020_CanPlaySetSlotById(int player, int slot, int id) {
    Ov020Effect card = {0};

    card.id = id;
    card.player = (u16)player;
    card.slot = (u16)slot;
    card.copy = (u16)(Ov020_GetSlot(player, slot)->card.player +
        Ov020_GetSlot(player, slot)->card.index * 2);
    card.event = 0;
    return Ov020_CanPlayHandOrSetCard(&card, 0);
}
