#include "../game/ov020_duel.h"

extern int func_ov020_021be394(int player, int slot);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetType(int id);
extern int Card_GetFlipKind(int id);

int func_ov020_021be608(int player, int slot, int keptOnly) {
    int controller;
    int baseController;
    int immunity;
    int index;
    Ov020Node *node;
    int source;
    int fromPlayer;
    int fromSlot;

    /* The result is not used in the original either. */
    Ov020_GetCardWord(player, 0, slot);
    controller = Ov020_GetSlot(player, slot)->card.player;
    baseController = controller;
    immunity = func_ov020_021be394(player, slot);
    if (Ov020_CountActiveCards(0x1632) != 0) {
        return controller;
    }
    controller ^= Ov020_GetSlot(player, slot)->flags & 1;
    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        source = data_ov020_0227fe14[index].pair;
        node = &data_ov020_0227fe14[index];
        index = node->next;
        switch (node->kind) {
        case 1:
            if (keptOnly != 0) {
                break;
            }
        case 5:
            if ((immunity & 1) != 0 && Card_GetType(source) == 0x16) {
                break;
            }
            if (Card_GetFlipKind(source) == 1 && Ov020_CountActiveCards(0x148e) != 0) {
                break;
            }
            switch (source) {
            case 0x11cf:
            case 0x1227:
            case 0x12c3:
            case 0x12d1:
            case 0x12e2:
            case 0x12fc:
            case 0x1322:
            case 0x13ab:
            case 0x13b0:
            case 0x13ea:
            case 0x142a:
            case 0x1430:
            case 0x1466:
            case 0x14cd:
            case 0x14ce:
            case 0x1581:
                controller = node->value & 1;
                break;
            case 0x1857:
                controller = baseController;
                break;
            }
            break;
        case 10:
            if (keptOnly != 0) {
                break;
            }
            fromPlayer = (u8)source;
            fromSlot = (u8)((u16)source >> 8);
            if (Ov020_GetSlot(fromPlayer, fromSlot)->card.id != 0 &&
                Ov020_GetSlot(fromPlayer, fromSlot)->faceUp != 0 &&
                ((Ov020_GetSlot(fromPlayer, fromSlot)->flags >> 5) & 1) == 0) {
                if ((immunity & ((player != fromPlayer) + 1)) > 0) {
                    if (Card_GetType(Ov020_GetSlot(fromPlayer, fromSlot)->card.id) != 0x17) {
                        break;
                    }
                }
                switch (Ov020_GetSlot(fromPlayer, fromSlot)->card.id) {
                case 0x1322:
                case 0x1466:
                    baseController = fromPlayer;
                    controller = fromPlayer;
                    break;
                case 0x13ea:
                    baseController = Ov020_GetSlot(fromPlayer, fromSlot)->counter;
                    controller = baseController;
                    break;
                }
            }
            break;
        }
    }
    return controller;
}
