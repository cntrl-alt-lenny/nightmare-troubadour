#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c7c78(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountMonstersInGrave(int player);
extern int func_ov020_021c4ba4(int player, int slot);

int Ov020_CanActivateRemoveMonstersByLevel(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int removable;
    int player;
    int slot;

    if (func_ov020_021c7c78(effect->player) != 0) {
        if (Ov020_SlotHasEffect(effect->player, 0xb, 0x14a0) != 0) {
            removable = Ov020_CountMonsters(effect->player);
        } else {
            removable = Ov020_CountMonstersInGrave(effect->player);
        }
        if (removable != 0) {
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot < 5; slot++) {
                    u16 id = Ov020_GetSlot(player, slot)->card.id;
                    int level = func_ov020_021c4ba4(player, slot);

                    if (Ov020_GetSlot(player, slot)->faceUp != 0 && id != 0 && level != 0
                            && level <= removable) {
                        return 2;
                    }
                }
            }
        }
    }
    return effect->category == 3 ? 0 : 3;
}
