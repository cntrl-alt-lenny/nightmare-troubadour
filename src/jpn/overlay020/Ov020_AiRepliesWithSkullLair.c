#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CountMonstersInGrave(int player);
extern int func_ov020_021c4a60(int player, int slot);

int Ov020_AiRepliesWithSkullLair(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int graveMonsters = Ov020_CountMonstersInGrave(effect->player);
    int slot;

    if (graveMonsters != 0) {
        for (slot = 0; slot < 5; slot++) {
            int id = Ov020_GetSlot(1 - effect->player, slot)->card.id;

            if (Ov020_GetSlot(1 - effect->player, slot)->faceUp != 0 && id != 0) {
                int level = func_ov020_021c4a60(1 - effect->player, slot);

                if (level != 0 && level <= graveMonsters) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
