#include "../game/ov020_duel.h"

extern int func_ov020_021be250(int player, int slot);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetType(int id);

int func_ov020_021c4284(int player, int slot, int *serialOut) {
    int id;
    int i;
    int side;
    u16 index;
    u32 serial;
    int attribute;
    int fromPlayer;
    int fromSlot;
    int immunity;

    serial = 0;
    id = Ov020_GetSlot(player, slot)->card.id;
    immunity = func_ov020_021be250(player, slot);
    if (serialOut) {
        *serialOut = 0;
    }
    if (id == 0) {
        return 0;
    }
    attribute = Card_GetAttribute(id);
    if (slot >= 5) {
        return attribute;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return attribute;
    }
    for (side = 0; side < 2; side++) {
        for (i = 5; i < 10; i++) {
            if (Ov020_GetSlot(side, i)->card.id == 0x171f &&
                (~((Ov020_GetSlot(side, i)->flags >> 1) & 1) &
                 (Ov020_GetSlot(side, i)->faceUp &
                  ~((Ov020_GetSlot(side, i)->flags >> 5) & 1))) &&
                Ov020_GetSlot(side, i)->serial > serial &&
                Ov020_GetSlot(side, i)->counter != 0) {
                serial = Ov020_GetSlot(side, i)->serial;
                attribute = Ov020_GetSlot(side, i)->counter;
            }
        }
    }
    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        int source = data_ov020_0227fb74[index].pair;
        Ov020Node *node = &data_ov020_0227fb74[index];

        fromPlayer = (u8)source;
        fromSlot = (u8)((u16)source >> 8);
        index = node->next;
        switch (node->kind) {
        case 5:
            switch (source) {
            case 0x1472:
                if (serial == 0) {
                    switch (id) {
                    case 0x1472:
                        attribute = 5;
                        break;
                    case 0x1636:
                        attribute = 3;
                        break;
                    }
                }
                break;
            }
            break;
        case 10:
            if (Ov020_GetSlot(fromPlayer, fromSlot)->card.id != 0 &&
                (~((Ov020_GetSlot(fromPlayer, fromSlot)->flags >> 1) & 1) &
                 (Ov020_GetSlot(fromPlayer, fromSlot)->faceUp &
                  ~((Ov020_GetSlot(fromPlayer, fromSlot)->flags >> 5) & 1))) &&
                Ov020_GetSlot(fromPlayer, fromSlot)->serial > serial) {
                if ((immunity & ((player != fromPlayer) + 1)) <= 0 ||
                    Card_GetType(Ov020_GetSlot(fromPlayer, fromSlot)->card.id) == 0x17) {
                    if (Ov020_GetSlot(fromPlayer, fromSlot)->card.id == 0x145b) {
                        serial = Ov020_GetSlot(fromPlayer, fromSlot)->serial;
                        attribute = Ov020_GetSlot(fromPlayer, fromSlot)->counter;
                    }
                }
            }
            break;
        }
    }
    if (serialOut) {
        *serialOut = serial;
    }
    return attribute;
}
