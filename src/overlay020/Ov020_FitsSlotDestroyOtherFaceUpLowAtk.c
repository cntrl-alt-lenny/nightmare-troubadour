typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

/* unk0_13 and unk0_22 together are compared with the 8 bits at unk4_5. */
typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021c023c(Ov020Effect *card, int side, int slot, int check);
extern int func_ov020_021c0274(int player, int slot);

int Ov020_FitsSlotDestroyOtherFaceUpLowAtk(Ov020Effect *effect, int player, int slot) {
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (Ov020_GetSlotAttack(player, slot) > 1000) {
        return 0;
    }
    if (effect->unk4_5 == func_ov020_021ca8b8(player, slot)->unk0_13 + func_ov020_021ca8b8(player, slot)->unk0_22 * 2) {
        return 0;
    }
    if (func_ov020_021c023c(effect, player, slot, 1) == 0) {
        return 0;
    }
    return func_ov020_021c0274(player, slot) != 0;
}
