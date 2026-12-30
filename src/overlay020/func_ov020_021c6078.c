typedef unsigned short u16;
typedef unsigned int u32;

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

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int func_ov020_021bdbe4(int copy);
extern u32 Card_GetLevel(int id);
extern Ov020Node *Ov020_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov020Node *, void *), void *context);
extern int func_ov020_021c61e8(Ov020Node *a, void *b);
extern int func_ov020_021be67c(int id, int attribute);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c2d98(int cardId);
extern int func_ov020_021bc3bc(int player, int slot, int effectId);

int func_ov020_021c6078(int player, int copy) {
    Unk_021c61e8_b context;
    int count;
    int level;
    int i;
    int id = func_ov020_021bdbe4(copy);
    int baseLevel = Card_GetLevel(id);

    if (baseLevel == 0) {
        return 0;
    }
    context.unk0 = copy;
    context.unk4 = baseLevel;
    Ov020_FindSlotNodeWhere(0, 0xb, func_ov020_021c61e8, &context);
    level = context.unk4;
    if (func_ov020_021be67c(id, 3) != 0) {
        for (i = 0; i < 2; i++) {
            if (func_ov020_021ca8b8(i, 0xa)->unk0 == 0x150b &&
                (func_ov020_021ca8b8(i, 0xa)->unkC &
                 ~((func_ov020_021ca8b8(i, 0xa)->unk14 >> 5) & 1) &
                 ~((func_ov020_021ca8b8(i, 0xa)->unk14 >> 1) & 1)) != 0) {
                if (func_ov020_021c2d98(func_ov020_021ca8b8(i, 0xa)->unk0) != 0) {
                    level--;
                    if (level < 1) {
                        level = 1;
                    }
                }
            }
        }
    }
    count = func_ov020_021bc3bc(player, 0xb, 0x15c7);
    if (count != 0) {
        level -= count * 2;
        if (level < 1) {
            level = 1;
        }
    }
    return level;
}
