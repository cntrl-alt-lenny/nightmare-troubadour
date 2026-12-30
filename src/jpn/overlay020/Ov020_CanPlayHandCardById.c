#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_selection.h"

int Ov020_CanPlayHandCardById(int side, int handIndex, int id) {
    Ov020Effect card = {0};
    Ov020CardWord *flags;
    u16 index;
    Ov020Player *player = &gOv020_Duel.players[side & 1];
    card.id = id;
    card.player = (u16)side;
    card.slot = HAND;
    flags = &player->hand[handIndex];
    index = flags->index * 2 + flags->player;
    card.copy = index;
    card.event = 0;
    return Ov020_CanPlayHandOrSetCard(&card, 0);
}
