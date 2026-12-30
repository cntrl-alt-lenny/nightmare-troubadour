#include "game/ov020_duel.h"

typedef struct {
    int unk0;
    int unk4;
} Unk_021c61e8_b;

extern int func_ov020_021c0448(int player, int slot);
extern u32 Card_GetLevel(int id);
extern u32 Card_GetType(int id);
extern Ov020Node *Ov020_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov020Node *, Unk_021c61e8_b *), Unk_021c61e8_b *context);
extern int func_ov020_021c61e8(Ov020Node *a, Unk_021c61e8_b *b);
extern int func_ov020_021c63d4(int a, int b, int c);

int func_ov020_021c6c60(int player, int slot) {
    Unk_021c61e8_b context;
    int level;
    int mask;
    u16 index;
    int id;
    int baseLevel;
    int fieldId;
    int i;

    id = Ov020_GetSlot(player, slot)->card.id;
    mask = func_ov020_021c0448(player, slot);
    if (id == 0) {
        return 0;
    }
    baseLevel = Card_GetLevel(id);
    if (slot >= 5) {
        return baseLevel;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return baseLevel;
    }
    context.unk0 = Ov020_GetSlot(player, slot)->card.player +
                   Ov020_GetSlot(player, slot)->card.index * 2;
    context.unk4 = baseLevel;
    Ov020_FindSlotNodeWhere(0, 11, func_ov020_021c61e8, &context);
    level = context.unk4;

    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        Ov020Node *node = &data_ov020_022821f4[index];
        int source = node->pair;
        int fromPlayer = (u8)source;
        int fromSlot = (u8)((u16)source >> 8);

        index = node->next;
        switch (node->kind) {
        case 1:
            if (source == 0x15c7) {
                level -= node->value * 2;
            }
            break;
        case 5:
            if (source == 0x1472) {
                switch (id) {
                case 0x1472:
                    level = 4;
                    break;
                case 0x1636:
                    level = 10;
                    break;
                }
            }
            break;
        case 10:
            if (Ov020_GetSlot(fromPlayer, fromSlot)->card.id != 0 &&
                ((Ov020_GetSlot(fromPlayer, fromSlot)->flags >> 5) & 1) == 0) {
                if ((mask & ((player != fromPlayer) + 1)) > 0 &&
                    Card_GetType(Ov020_GetSlot(fromPlayer, fromSlot)->card.id) != 0x17) {
                    break;
                }
                if (Ov020_GetSlot(fromPlayer, fromSlot)->card.id == 0x15e3) {
                    level -= 2;
                }
            }
            break;
        }
    }

    for (i = 0; i < 2; i++) {
        fieldId = Ov020_GetSlot(i, 10)->card.id;
        if (fieldId != 0 &&
            (~((Ov020_GetSlot(i, 10)->flags >> 1) & 1) &
             (Ov020_GetSlot(i, 10)->faceUp &
              ~((Ov020_GetSlot(i, 10)->flags >> 5) & 1))) != 0 &&
            (mask & ((player != i) + 1)) <= 0) {
            if (fieldId == 0x150b && func_ov020_021c63d4(player, slot, 3) != 0) {
                level--;
            }
        }
    }
    if (level < 1) {
        level = 1;
    }
    return level;
}
