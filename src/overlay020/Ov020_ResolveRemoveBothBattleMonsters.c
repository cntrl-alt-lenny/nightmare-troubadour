#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Ov020_0227f948 data_ov020_0227f948[];
extern Ov020DuelView data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021d6f18(Ov020Effect *effect, int combatant, int flags);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);

int Ov020_ResolveRemoveBothBattleMonsters(Ov020Effect *effect) {
    int i;

    for (i = 0; i < 2; i++) {
        Ov020_0227f948 *card = &data_ov020_0227f948[data_ov020_0228204c.turnPlayer ^ i];

        if (card->destroy != 0) {
            func_ov020_021d6f18(effect, i, 0);
        } else if (card->copy == func_ov020_021ca8b8(card->player, card->slot)->player
                                 + (func_ov020_021ca8b8(card->player, card->slot)->index << 1)) {
            Ov020_RemoveSlotFromPlay(effect, card->player, card->slot, 0);
        }
    }
    return 0;
}
