#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

int Ov020_RemoveGraveCardAt(int player, int index) {
    player &= 1;
    if (index < gOv020_Duel_GraveCount[player].value) {
        gOv020_Duel_GraveCount[player].value--;
        if (index < gOv020_Duel_GraveCount[player].value) {
            do {
                Ov020_CopyCardWord(&gOv020_Duel.players[player].grave[index],
                                    &gOv020_Duel.players[player].grave[index + 1]);
                index++;
            } while (index < gOv020_Duel.players[player].graveCount);
        }
        return 1;
    }
    return 0;
}
