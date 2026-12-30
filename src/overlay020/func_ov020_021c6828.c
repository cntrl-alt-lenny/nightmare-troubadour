#include "game/ov020_duel.h"

extern int func_ov020_021c0448(int player, int slot);
extern u32 Card_GetType(int id);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_021c6828(int player, int slot, int exclude) {
    int index;
    int fromPlayer;
    int fromSlot;
    int i;
    int side;
    int latest;
    int result;
    int id;
    int immunity;
    int kind;
    Ov020Node *node;
    int source;

    latest = 0;
    id = Ov020_GetSlot(player, slot)->card.id;
    immunity = func_ov020_021c0448(player, slot);
    if (id == 0) {
        return 0;
    }
    result = Card_GetType(id);
    if (slot >= 5) {
        return (u16)result;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return (u16)result;
    }
    for (side = 0; side < 2; side++) {
        for (i = 0; i < 5; i++) {
            if (Ov020_IsCardActiveAt(side, i, 0x12a1) != 0 &&
                Ov020_SlotHasEffectValue(side, i, 0x12a1, player) != 0 &&
                Ov020_GetSlot(side, i)->serial > latest &&
                exclude != Ov020_GetSlot(side, i)->serial) {
                latest = Ov020_GetSlot(side, i)->serial;
                result = 10;
            }
            if (Ov020_IsCardActiveAt(side, i + 5, 0x1357) != 0 &&
                Ov020_GetSlot(side, i + 5)->serial > latest &&
                exclude != Ov020_GetSlot(side, i + 5)->serial &&
                Ov020_GetSlot(side, i + 5)->counter != 0) {
                latest = Ov020_GetSlot(side, i + 5)->serial;
                result = Ov020_GetSlot(side, i + 5)->counter;
            }
        }
    }
    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        node = &data_ov020_022821f4[index];
        source = node->pair;
        kind = node->kind;
        fromPlayer = (u8)source;
        fromSlot = (u8)((u16)source >> 8);
        index = node->next;
        switch (kind) {
        case 1:
        case 2:
        case 3:
        case 4:
            switch (source) {
            case 0x15ae:
                if (node->value > latest) {
                    latest = node->value;
                    result = 1;
                }
                break;
            }
            break;
        case 5:
            switch (source) {
            case 0x1472:
                if (latest == 0) {
                    switch (id) {
                    case 0x1472:
                        result = 20;
                        break;
                    case 0x1636:
                        result = 14;
                        break;
                    }
                }
                break;
            }
            break;
        case 10:
            if (Ov020_GetSlot(fromPlayer, fromSlot)->card.id != 0 &&
                (Ov020_GetSlot(fromPlayer, fromSlot)->faceUp &
                 ~((Ov020_GetSlot(fromPlayer, fromSlot)->flags >> 5) & 1) &
                 ~((Ov020_GetSlot(fromPlayer, fromSlot)->flags >> 1) & 1)) != 0 &&
                Ov020_GetSlot(fromPlayer, fromSlot)->serial > latest &&
                exclude != Ov020_GetSlot(fromPlayer, fromSlot)->serial) {
                if ((immunity & ((player != fromPlayer) + 1)) > 0) {
                    if (Card_GetType(Ov020_GetSlot(fromPlayer, fromSlot)->card.id) != 0x17) {
                        break;
                    }
                }
                switch (Ov020_GetSlot(fromPlayer, fromSlot)->card.id) {
                case 0x149f:
                    latest = Ov020_GetSlot(fromPlayer, fromSlot)->serial;
                    result = 1;
                    break;
                }
            }
            break;
        }
    }
    return (u16)result;
}
