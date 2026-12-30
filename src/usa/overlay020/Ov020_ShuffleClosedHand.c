#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_IsHandOpen(int player);

int Ov020_ShuffleClosedHand(int player) {
    Ov020CardWord temp;
    int i;
    Ov020CardWord *last;
    Ov020CardWord *pick;

    if (Ov020_IsHandOpen(player) != 0) {
        return 0;
    }
    if (gOv020_HandCounts[player & 1].value < 2) {
        return 1;
    }
    i = gOv020_HandCounts[player & 1].value - 1;
    if (i > 0) {
        last = &gOv020_Duel.players[player & 1].hand[i];
        do {
            pick = &gOv020_Duel.players[player & 1].hand[Ov020_Random(i + 1)];
            Ov020_CopyCardWord(&temp, pick);
            Ov020_CopyCardWord(pick, last);
            Ov020_CopyCardWord(last, &temp);
            i--;
            last--;
        } while (i > 0);
    }
    return 1;
}
