typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b4];
    int unk9B4;
    u32 unk9B8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_CountInGraveByType(int player, int a);

int Ov020_CanStillEnterBattlePhase(int player) {
    if (data_ov020_0228204c.unk9B4 == 0) {
        return 0;
    }
    if (data_ov020_0228204c.unk9B8 > 3) {
        return 0;
    }
    if ((Ov020_GetSlot(player, 0xb)->unk14 >> 18) & 1) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x15f0) != 0) {
        return 0;
    }
    if (func_ov020_021c45c8(0, 0x16d4) != 0 && Ov020_CountInGraveByType(0, 0x16) == 0) {
        return 0;
    }
    if (func_ov020_021c45c8(1, 0x16d4) != 0 && Ov020_CountInGraveByType(1, 0x16) == 0) {
        return 0;
    }
    return 1;
}
