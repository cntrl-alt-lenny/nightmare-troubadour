#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"

extern void Ov020_OpenCardList(int player, int mode, int card, int filter);

int Ov020_ResolveAncientTelescope(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;

    if (gOv020_Duel_DeckCount[(1 - player) & 1].value != 0 && gOv020_PlayerTypes[player] != 1) {
        Ov020_OpenCardList(player, 5, effect->id, 0);
    }
    return 0;
}
