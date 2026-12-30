#include "game/ov020_effect.h"
#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

typedef struct {
    int player;
    int slot;
    int unk8;
    int copy;
    u8 pad10[0x1c - 0x10];
    int destroy;
    u8 pad20[0x28 - 0x20];
} Unk_0227f948;

extern Unk_0227f948 data_ov020_0227f948[];
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveReturnAttackerToHand(Ov020Effect *effect) {
    Unk_0227f948 *entry = &data_ov020_0227f948[data_ov020_0228204c.turnPlayer];

    if (entry->destroy == 0) {
        if (entry->copy == Ov020_GetSlot(entry->player, entry->slot)->card.index * 2
                + Ov020_GetSlot(entry->player, entry->slot)->card.player) {
            Ov020_ReturnSlotToHand(effect, entry->player, entry->slot);
        }
    }
    return 0;
}
