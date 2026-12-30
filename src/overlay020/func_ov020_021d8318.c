typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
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
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020Node data_ov020_022821f4[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsToon(int id);
extern int Card_IsSpirit(int id);
extern int func_ov020_021d7d60(int player, int slot, int kind, int flags, int id);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021c006c(int player, int slot, int cardId, int sourceSlot, int check);
extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021bbe8c(Ov020Node *node, int a);

void func_ov020_021d8318(Unk_021ca8b8 *saved, int player, int slot, int flags) {
    int index;
    int id = saved->id;
    int flag2 = (flags & 2) ? 1 : 0;
    int flag4 = (flags & 4) ? 1 : 0;
    int base = flags & 0x10000;

    switch (id) {
    case 0x12be:
        if (flag2) {
            int side;

            for (side = 0; side < 2; side++) {
                int owner = data_ov020_0228204c.unk9B0 ^ side;
                int i;

                for (i = 0; i < 5; i++) {
                    if ((~((func_ov020_021ca8b8(owner, i)->unk14 >> 1) & 1) &
                         (func_ov020_021ca8b8(owner, i)->unkC &
                          ~((func_ov020_021ca8b8(owner, i)->unk14 >> 5) & 1))) &&
                        Card_IsToon(func_ov020_021ca8b8(owner, i)->id)) {
                        func_ov020_021d7d60(owner, i, 0xe, base + 2 + (owner != player ? 1 : 0), id);
                    }
                }
            }
        }
        break;
    case 0x137d:
    case 0x16a2:
    case 0x1768:
    case 0x17b7:
        if (id == func_ov020_021ca8b8(player, slot)->id &&
            (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
             (func_ov020_021ca8b8(player, slot)->unkC &
              ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1)))) {
            int target = Ov020_GetEquippedSlot(player, slot);

            if (target != 0xffff) {
                int targetPlayer = (u8)target;
                int targetSlot = (u8)(target >> 8);

                if (func_ov020_021ca8b8(targetPlayer, targetSlot)->id != 0 &&
                    func_ov020_021c006c(targetPlayer, targetSlot, id, slot, 1)) {
                    func_ov020_021d7d60(targetPlayer, targetSlot, 0xe,
                        base + 2 + (targetPlayer != player ? 1 : 0), id);
                }
            }
        }
        break;
    case 0x1366:
    case 0x1880:
    case 0x1881:
        if (!flag2) {
            break;
        }
        /* fall through */
    case 0x12d3:
    case 0x15e6:
    case 0x1625:
        if (id == func_ov020_021ca8b8(player, slot)->id &&
            (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
             (func_ov020_021ca8b8(player, slot)->unkC &
              ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1)))) {
            int target = Ov020_GetEquippedSlot(player, slot);

            if (target != 0xffff) {
                int targetPlayer = (u8)target;
                int targetSlot = (u8)(target >> 8);

                if (func_ov020_021ca8b8(targetPlayer, targetSlot)->id != 0 &&
                    func_ov020_021ca8b8(targetPlayer, targetSlot)->unkC != 0) {
                    if (!(id != 0x1625 && id != 0x1880 && id != 0x1881)) {
                        func_ov020_021d7d60(targetPlayer, targetSlot, 0xf,
                            base + (targetPlayer != player ? 1 : 0), id);
                    } else if (func_ov020_021c006c(targetPlayer, targetSlot, id, slot, 1)) {
                        func_ov020_021d7d60(targetPlayer, targetSlot, 0xe,
                            base + 2 + (targetPlayer != player ? 1 : 0), id);
                    }
                }
            }
        }
        break;
    case 0x1468:
    case 0x1497:
    case 0x1498:
    case 0x1499:
    case 0x149a:
        if (slot >= 5 && func_ov020_021c45c8(player, 0x1468)) {
            int i;

            for (i = 5; i < 10; i++) {
                if (i != slot && func_ov020_021ca8b8(player, i)->id != 0 &&
                    func_ov020_021ca8b8(player, i)->unkC != 0) {
                    switch (func_ov020_021ca8b8(player, i)->id) {
                    case 0x1468:
                    case 0x1497:
                    case 0x1498:
                    case 0x1499:
                    case 0x149a:
                        func_ov020_021d7d60(player, i, 0xe, base + 2, 0x1468);
                        break;
                    }
                }
            }
        }
        break;
    case 0x150e:
        if (slot >= 5 &&
            (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
             (func_ov020_021ca8b8(player, slot)->unkC &
              ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1)))) {
            int side;

            for (side = 0; side < 2; side++) {
                int owner = data_ov020_0228204c.unk9B0 ^ side;
                int i;

                for (i = 0; i < 5; i++) {
                    if (func_ov020_021ca8b8(owner, i)->unkC != 0 &&
                        Card_IsSpirit(func_ov020_021ca8b8(owner, i)->id)) {
                        func_ov020_021d7d60(owner, i, 0xb, 0, 0x150e);
                    }
                }
            }
        }
        break;
    }

    index = saved->unk12;
    if (index != 0) {
        int linkFlags = base + 2 + (flag2 << 19) + (flag4 << 20);

        do {
            Ov020Node *node = &data_ov020_022821f4[index];

            index = node->unk6;
            if (func_ov020_021bbe8c(node, flag2)) {
                int source = node->unk0;

                func_ov020_021d7d60((u8)source, (u8)((u16)source >> 8), 0xe, linkFlags, 0);
            }
        } while (index != 0);
    }
}
