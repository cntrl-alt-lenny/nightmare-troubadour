#include "../game/ov020_core.h"
#include "../game/ov020_player.h"

extern void func_ov020_02245fb4(int player, int slot, Ov020CardStats *stats);
extern void func_ov020_02245e28(int player, int slot, Ov020CardStats *stats);

int func_ov020_02242d20(int viewer, int player, int exclude, int useAttack, int useDefence) {
    Ov020CardStats stats;
    int bestSlot;
    int score;
    int i;
    int bestScore;

    bestSlot = -1;
    bestScore = -1;
    for (i = 0; i < 5; i++) {
        if (i != exclude && Ov020_GetSlot(player, i)->card.id != 0) {
            score = 0;
            if (viewer == player) {
                func_ov020_02245fb4(player, i, &stats);
            } else {
                func_ov020_02245e28(player, i, &stats);
            }
            if (useAttack != 0) {
                score = stats.attack;
                if (score < 0) {
                    score = 0;
                }
            }
            if (useDefence != 0) {
                if (score <= stats.defense) {
                    score = stats.defense;
                }
            }
            if (score > bestScore) {
                bestSlot = i;
                bestScore = score;
            }
        }
    }
    return bestSlot;
}
