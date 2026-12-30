#include "game/ov020_duel.h"

extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

void Ov020_TriggerControlChangeEffects(int from, int to) {
    int player = from & 0xff;
    int slot = (from >> 8) & 0xff;
    int newPlayer = to & 0xff;
    int newSlot = (to >> 8) & 0xff;
    u16 link;
    int cardId;

    if (player == newPlayer) {
        return;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return;
    }
    link = Ov020_GetSlot(player, slot)->chain;
    while (link != 0) {
        Ov020Node *node = &data_ov020_022821f4[link];
        int sourceSlot;
        int source = data_ov020_022821f4[link].pair;
        int sourcePlayer = source & 0xff;

        sourceSlot = ((u16)source >> 8) & 0xff;
        link = node->next;
        if (node->kind == 10 && Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id == 0x149d) {
            Ov020_QueueIncrementOrResetSlotCounter(sourcePlayer, sourceSlot, 0);
        }
    }
    cardId = Ov020_GetSlot(player, slot)->card.id;
    if (cardId != 0x118a && cardId != 0x11c9) {
        return;
    }
    if (newSlot >= 5) {
        return;
    }
    if (Ov020_GetSlot(player, slot)->counter != 0) {
        return;
    }
    if (func_ov020_021e04ec((((u32)newPlayer << 31) & 0x80000000) | 0x200000 |
                                    (((u32)newSlot << 16) & 0x1f0000) |
                                    (Ov020_GetSlot(player, slot)->card.id & 0xffff),
                (u16)(Ov020_GetSlot(player, slot)->card.player +
                      Ov020_GetSlot(player, slot)->card.index * 2),
                0) == 0) {
        return;
    }
    Ov020_QueueSetSlotCounter(newPlayer, newSlot, 1);
}
