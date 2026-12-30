#include "game/ov020_summon.h"

void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, int sourceAndFlags) {
    func_ov020_02241118(player, card, faceUp, ASK_POSITION, sourceAndFlags);
}
