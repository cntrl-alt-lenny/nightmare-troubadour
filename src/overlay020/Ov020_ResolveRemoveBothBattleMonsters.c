#include "game/ov020_effect.h"
#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

typedef struct {
    int player;
    int slot;
    int unk8;
    int copy;
    u8 pad10[0xc];
    int unk1C;
    u8 pad20[8];
} Unk_0227f948;

extern Unk_0227f948 data_ov020_0227f948[];
extern int func_ov020_021d6f18(Ov020Effect *effect, int combatant, int flags);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);

int Ov020_ResolveRemoveBothBattleMonsters(Ov020Effect *effect) {
    int i;

    for (i = 0; i < 2; i++) {
        Unk_0227f948 *card = &data_ov020_0227f948[data_ov020_0228204c.turnPlayer ^ i];

        if (card->unk1C != 0) {
            func_ov020_021d6f18(effect, i, 0);
        } else if (card->copy == Ov020_GetSlot(card->player, card->slot)->card.player
                                 + (Ov020_GetSlot(card->player, card->slot)->card.index << 1)) {
            Ov020_RemoveSlotFromPlay(effect, card->player, card->slot, 0);
        }
    }
    return 0;
}
