typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[3];
    u32 unk14;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 unk0;
    u32 localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9b0];
    u32 unk9b0;
    u8 pad9b4[0xa3c - 0x9b4];
    int unka3c;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x4c8];
    u32 unk4c8;
    u8 pad4cc[4];
    u8 unk4d0[0x20];
    u32 unk4f0[0x20];
} UnkState;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;
extern UnkState data_ov020_02280274;

extern int Card_IsMonster(int id);
extern int func_0202a464(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int func_ov020_021c3160(int player, u32 id);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021ef8c8(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021ef2ec(Ov020Effect *effect, Ov020Effect *other);

int func_ov020_021efb00(Ov020Effect *effect, Ov020Effect *other) {
    u32 i;

    if (effect->id == 0) {
        return 0;
    }
    if (effect->player == gOv020_DuelInfo.localPlayer) {
        data_ov020_0228204c.unka3c = 4;
    }
    effect->unk2_12 = 0;
    if (effect->swapPlayer) {
        return 0;
    }
    if (effect->slot == 11) {
        if (Card_IsMonster(effect->id)) {
            if (func_0202a464(effect->id) == 0) {
                return 0;
            }
            if (effect->id != 0xfee) {
                effect->unk2_12 = 2;
            }
        } else if (Card_GetType(effect->id) == 0x16) {
            if (func_ov020_021c3160(effect->player, effect->id) == 0) {
                return 0;
            }
            if (data_ov020_0228204c.unk9b0 != effect->player) {
                return 0;
            }
            if (Ov020_CountActiveCards(0x1390) != 0) {
                return 0;
            }
        } else {
            if (Ov020_SlotHasEffect(effect->player, 11, 0x14a5) == 0) {
                return 0;
            }
            if (func_ov020_021c3160(effect->player, effect->id) == 0) {
                return 0;
            }
        }
    } else {
        if (Card_IsMonster(effect->id)) {
            return 0;
        }
        if (effect->slot < 5u) {
            return 0;
        }
        if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC != 0) {
            return 0;
        }
        if ((func_ov020_021ca8b8(effect->player, effect->slot)->unk14 >> 19) & 1) {
            if (Card_GetType(effect->id) == 0x17 &&
                    func_ov020_021c45c8(effect->player, 0x146f) == 0) {
                if (effect->player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0228204c.unka3c = 1;
                }
                return 0;
            }
            if (Card_GetIcon(effect->id) == 5) {
                if (effect->player == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0228204c.unka3c = 1;
                }
                return 0;
            }
        }
        if (Ov020_SlotHasEffect(effect->player, effect->slot, 0x1390)) {
            return 0;
        }
    }
    if (data_ov020_02280274.unk4c8 == 0) {
        if (func_ov020_021ef8c8(effect, other) && func_ov020_021ef2ec(effect, other)) {
            return 1;
        }
    } else {
        for (i = 0; i < data_ov020_02280274.unk4c8; i++) {
            effect->event = data_ov020_02280274.unk4d0[i];
            effect->unk14 = data_ov020_02280274.unk4f0[i];
            if (func_ov020_021ef8c8(effect, other) && func_ov020_021ef2ec(effect, other)) {
                return 1;
            }
        }
    }
    return 0;
}
