typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Ov020Node;

typedef struct {
    int unk0;
    int unk4;
} Unk_021c61e8_b;

extern Ov020Node data_ov020_022821f4[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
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

    id = func_ov020_021ca8b8(player, slot)->unk0;
    mask = func_ov020_021c0448(player, slot);
    if (id == 0) {
        return 0;
    }
    baseLevel = Card_GetLevel(id);
    if (slot >= 5) {
        return baseLevel;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return baseLevel;
    }
    context.unk0 = func_ov020_021ca8b8(player, slot)->unk0_13 +
                   func_ov020_021ca8b8(player, slot)->unk0_22 * 2;
    context.unk4 = baseLevel;
    Ov020_FindSlotNodeWhere(0, 11, func_ov020_021c61e8, &context);
    level = context.unk4;

    index = func_ov020_021ca8b8(player, slot)->unk12;
    while (index != 0) {
        Ov020Node *node = &data_ov020_022821f4[index];
        int source = node->unk0;
        int fromPlayer = (u8)source;
        int fromSlot = (u8)((u16)source >> 8);

        index = node->unk6;
        switch (node->unk2) {
        case 1:
            if (source == 0x15c7) {
                level -= node->unk4 * 2;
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
            if (func_ov020_021ca8b8(fromPlayer, fromSlot)->unk0 != 0 &&
                ((func_ov020_021ca8b8(fromPlayer, fromSlot)->unk14 >> 5) & 1) == 0) {
                if ((mask & ((player != fromPlayer) + 1)) > 0 &&
                    Card_GetType(func_ov020_021ca8b8(fromPlayer, fromSlot)->unk0) != 0x17) {
                    break;
                }
                if (func_ov020_021ca8b8(fromPlayer, fromSlot)->unk0 == 0x15e3) {
                    level -= 2;
                }
            }
            break;
        }
    }

    for (i = 0; i < 2; i++) {
        fieldId = func_ov020_021ca8b8(i, 10)->unk0;
        if (fieldId != 0 &&
            (~((func_ov020_021ca8b8(i, 10)->unk14 >> 1) & 1) &
             (func_ov020_021ca8b8(i, 10)->unkC &
              ~((func_ov020_021ca8b8(i, 10)->unk14 >> 5) & 1))) != 0 &&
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
