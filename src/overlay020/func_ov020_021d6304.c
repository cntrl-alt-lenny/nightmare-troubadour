#include "game/ov020_duel.h"

extern void Ov020_QueueUpdateEffectNode(int player, int slot, int index, int kind, u16 value);

void func_ov020_021d6304(int player, int slot) {
    int current = Ov020_GetSlot(player, slot)->chain;
    int next;
    int sourcePlayer;
    int sourceSlot;
    int controller;

    if (current == 0) {
        return;
    }
    do {
        Ov020Node *node = &data_ov020_022821f4[current];

        next = node->next;
        if (node->kind == 10) {
            int source = node->pair;

            sourcePlayer = source & 0xff;
            sourceSlot = ((u16)source >> 8) & 0xff;
            if (Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id != 0 &&
                    Ov020_GetSlot(sourcePlayer, sourceSlot)->faceUp != 0 &&
                    !((Ov020_GetSlot(sourcePlayer, sourceSlot)->flags >> 5) & 1)) {
                controller = -1;
                switch (Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id) {
                case 0x1322:
                case 0x1466:
                    controller = sourcePlayer;
                    break;
                case 0x13ea:
                    controller = Ov020_GetSlot(sourcePlayer, sourceSlot)->counter;
                    break;
                }
                if (controller >= 0) {
                    Ov020_QueueUpdateEffectNode(player, slot, current, 5, (u16)controller);
                }
            }
        }
        current = next;
    } while (next != 0);
}
