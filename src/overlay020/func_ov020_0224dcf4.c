typedef unsigned char u8;
typedef unsigned int u32;

typedef int (*Ov020AiFilter)(int player, int slot, int index);
typedef int (*Ov020SlotFilter)(int player, int slot);

typedef struct {
    u8 pad0[0xa28];
    int unkA28;
} Unk_0228204c;

typedef struct {
    int lifePoints;
    u8 pad4[0xc - 4];
    u32 unkC;
    u8 pad10[0x7cc - 0x10];
} UnkPlayer;

extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_AiGetTargetMask(Ov020AiFilter filter);
extern int func_ov020_022503c0(int player, u32 mask, int unk2);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern int func_ov020_0224ffac(int player, u32 mask, int limitTo1400);
extern int func_ov020_0224fd68(int player, Ov020AiFilter filter);
extern int func_ov020_02250728(int player, u32 mask, Ov020SlotFilter filter);
extern int func_ov020_022502c0(int player, u32 mask);
extern int Ov020_AiPickRandomSlot(int player, unsigned int mask);
extern int func_ov020_0224fa80(int player, int slot);
extern int func_ov020_0224fc48(int player, int slot);

void func_ov020_0224dcf4(int player, int cardId, Ov020AiFilter filter) {
    u32 mask;
    int slot;
    u32 j;
    int i;
    UnkPlayer *own;
    int side;

    data_ov020_0228204c.unkA28 = player;
    mask = Ov020_AiGetTargetMask(filter);

    switch (cardId) {
    case 1:
        slot = func_ov020_022503c0(1 - player, mask, 0);
        if (slot >= 0) {
            func_ov020_0222c098(1 - player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_0224ffac(player, mask, 0);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        break;
    case 2:
    case 0x132b:
    case 0x16d3:
    case 0x1888:
        slot = func_ov020_0224fd68(player, filter);
        if (slot >= 0) {
            func_ov020_0222c098(player, 0xb, slot, 0xb);
            return;
        }
        break;
    case 0x139c:
        slot = func_ov020_02250728(player, mask, func_ov020_0224fa80);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        break;
    case 0x1544:
    case 0x15f3:
        slot = func_ov020_022503c0(1 - player, mask, 1);
        if (slot >= 0) {
            func_ov020_0222c098(1 - player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_022502c0(player, mask);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        break;
    case 0x142a:
        slot = func_ov020_02250728(player, mask, func_ov020_0224fc48);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_022502c0(player, mask);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        break;
    case 0x12dc:
    case 0x1578:
    case 0x16df:
    case 0x1764:
        slot = func_ov020_022503c0(1 - player, mask, 0);
        if (slot >= 0) {
            func_ov020_0222c098(1 - player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_022502c0(player, mask);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        break;
    }

    own = &data_ov020_0228104c[player & 1];
    for (i = 0; i < 2; i++) {
        side = player ^ (i == 0);
        for (j = 0; j < own->unkC; j++) {
            if (filter(side, 0xb, j) != 0) {
                func_ov020_0222c098(side, 0xb, j, 0xb);
                return;
            }
        }
    }

    slot = Ov020_AiPickRandomSlot(1 - player, mask);
    if (slot >= 0) {
        func_ov020_0222c098(1 - player, slot, 0, 0xb);
        return;
    }
    slot = Ov020_AiPickRandomSlot(player, mask);
    if (slot >= 0) {
        func_ov020_0222c098(player, slot, 0, 0xb);
    }
}
