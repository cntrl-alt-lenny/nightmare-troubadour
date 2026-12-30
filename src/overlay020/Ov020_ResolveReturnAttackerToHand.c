#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_0227f948 data_ov020_0227f948[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveReturnAttackerToHand(Ov020Effect *effect) {
    Ov020_0227f948 *entry = &data_ov020_0227f948[data_ov020_0228204c.turnPlayer];

    if (entry->destroy == 0) {
        if (entry->copy == func_ov020_021ca8b8(entry->player, entry->slot)->index * 2
                + func_ov020_021ca8b8(entry->player, entry->slot)->player) {
            Ov020_ReturnSlotToHand(effect, entry->player, entry->slot);
        }
    }
    return 0;
}
