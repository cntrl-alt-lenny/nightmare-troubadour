typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    char pad0[0xa3c];
    int unkA3C;
} Unk_0228204c;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021c0448(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_021c2c04(int player, int slot);
extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021bce40(int player, int slot, int sourceId);

int func_ov020_021c27a8(int player, int slot) {
    int immunity = func_ov020_021c0448(player, slot);

    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if ((func_ov020_021ca8b8(player, slot)->unk14 >> 20) & 1) {
        if (player == gOv020_DuelInfo.unk4) {
            data_ov020_0228204c.unkA3C = 3;
        }
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x12ce) == 0 &&
            Ov020_SlotHasEffect(player, 11, 0x131e) == 0 &&
            func_ov020_021bce70(player, slot, 0x1103) == 0 &&
            func_ov020_021bce70(player, slot, 0x1243) == 0 &&
            func_ov020_021bce70(player, slot, 0x14b2) == 0 &&
            func_ov020_021bce70(player, slot, 0x1743) == 0 &&
            Ov020_CountActiveCards(0x1284) -
                    (func_ov020_021ca8b8(player, slot)->unk0 == 0x1284) <= 0 &&
            Ov020_SlotHasEffect(player, slot, 0x17b3) == 0 &&
            !(Ov020_CountActiveCards(0x10ef) != 0 &&
                    func_ov020_021ca8b8(player, slot)->unkC != 0 &&
                    func_ov020_021c6c50(player, slot) == 1) &&
            !(Ov020_CountActiveCards(0x15fb) != 0 &&
                    func_ov020_021ca8b8(player, slot)->unkC != 0)) {
        if (func_ov020_021c2c04(player, slot) != 0) {
            if (player == gOv020_DuelInfo.unk4) {
                data_ov020_0228204c.unkA3C = 0x10;
            }
            return 0;
        }
        if ((~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
                    (func_ov020_021ca8b8(player, slot)->unkC &
                     ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) == 0 ||
                Ov020_SlotHasEffect(player, slot, 0x1419) == 0) {
            if ((immunity & 2) != 0 ||
                    (func_ov020_021c45c8(1 - player, 0x165e) == 0 &&
                     func_ov020_021c45c8(1 - player, 0x187c) == 0)) {
                if (func_ov020_021bce40(player, slot, 0x1842) == 0) {
                    return 1;
                }
            }
        }
    }
    if (player == gOv020_DuelInfo.unk4) {
        data_ov020_0228204c.unkA3C = 0x12;
    }
    return 0;
}
