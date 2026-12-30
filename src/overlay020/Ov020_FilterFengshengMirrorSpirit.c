#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_turn.h"
#include "game/ov020_battle.h"
#include "game/ov020_selection.h"

extern int Card_IsSpirit(int id);

int Ov020_FilterFengshengMirrorSpirit(int player, int area, int index) {
    if (player != TURN.requestPlayer && area == HAND) {
        int id = DUEL.players[player & 1].hand[index].id;
        if (Card_IsSpirit(id) != 0) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
