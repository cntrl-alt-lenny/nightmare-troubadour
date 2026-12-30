#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_022426bc(int player, int slot, int unk2);

int Ov020_AiCountPriorityMonsterTargets(Ov020Effect *effect, int player, int unused) {
    int slot;
    int count = 0;

    for (slot = 0; slot <= 4; slot++) {
        if (Ov020_GetSlot(player, slot)->faceUp != 0 &&
            Ov020_EffectFitsSlot(effect, player, slot) != 0 &&
            func_ov020_022426bc(player, slot, 0) != 0) {
            count++;
        }
    }
    return count;
}
