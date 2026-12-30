#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetEquippedSlot(int player, int slot);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int func_ov020_021e56cc(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021e5804(Ov020Effect *effect, int player, int slot);

int func_ov020_021ba4b4(int player, int slot, int targetPlayer, int targetSlot) {
    int target;
    Ov020Effect effect;
    int *words;

    target = Ov020_GetEquippedSlot(player, slot);
    words = (int *)&effect;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    effect.id = Ov020_GetSlot(player, slot)->card.id;
    effect.player = (u16)player;
    effect.slot = (u16)slot;
    effect.category = 0;
    effect.copy = (u16)(Ov020_GetSlot(player, slot)->card.player +
                        (Ov020_GetSlot(player, slot)->card.index << 1));
    if (target != 0xffff) {
        if (Ov020_GetSlotLinkKind(target & 0xff, (target >> 8) & 0xff, player, slot) == 13) {
            return func_ov020_021e56cc(&effect, targetPlayer, targetSlot);
        }
    }
    return func_ov020_021e5804(&effect, targetPlayer, targetSlot) == 1;
}
