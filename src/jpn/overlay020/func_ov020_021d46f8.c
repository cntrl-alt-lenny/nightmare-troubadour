#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern void func_ov020_021d3fd8(int player, int slot, int unused);
extern u16 func_ov020_021ba65c(int player, int slot, int sourceId, int requireActive);
extern u32 Card_GetType(int id);
extern void Ov020_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_021e560c(Ov020Effect *effect, int player, int slot);

int func_ov020_021d46f8(int player, int slot) {
    u16 index;
    int found;
    Ov020Node *node;
    int source;
    int fromPlayer;
    int fromSlot;
    int id;

    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        func_ov020_021d3fd8(player, slot, 0);
    } else {
        found = func_ov020_021ba65c(player, slot, 0x1660, 1);
        index = Ov020_GetSlot(player, slot)->chain;
        while (index != 0) {
            source = data_ov020_0227fb74[index].pair;
            node = &data_ov020_0227fb74[index];
            fromSlot = (u8)((u16)source >> 8);
            fromPlayer = (u8)source;
            index = node->next;
            if (node->kind >= 10) {
                id = Ov020_GetSlot(fromPlayer, fromSlot)->card.id;
                if (found != 0xffff && found != source &&
                    (Card_GetType(id) != 0x17 || node->kind != 10)) {
                    Ov020_DisableSlotCopyAndShowNegation(fromPlayer, fromSlot,
                                        Ov020_GetSlot(fromPlayer, fromSlot)->card.player +
                                        Ov020_GetSlot(fromPlayer, fromSlot)->card.index * 2);
                    Ov020_QueueSetSlotFlag(fromPlayer, fromSlot, 6, 1);
                    Ov020_DestroySlotBySourceId(fromPlayer, fromSlot, (u8)found != fromPlayer, 0x1660);
                    return 1;
                }
                switch (node->kind) {
                case 10:
                case 11: {
                    Ov020Effect effect = {0};

                    effect.id = id;
                    effect.player = fromPlayer;
                    effect.slot = fromSlot;
                    effect.category = 1;
                    effect.copy = Ov020_GetSlot(fromPlayer, fromSlot)->card.player +
                                  Ov020_GetSlot(fromPlayer, fromSlot)->card.index * 2;
                    if (func_ov020_021e560c(&effect, player, slot) == 0) {
                        Ov020_DestroySlotBySourceId(fromPlayer, fromSlot, 0, 0);
                        return 1;
                    }
                    break;
                }
                }
            }
        }
    }
    return 0;
}
