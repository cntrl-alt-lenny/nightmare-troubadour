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
    int unk0;
    int substep;
    int pad8[3];
    int unk14;
    int unk18;
    int pad1C[11];
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int pad58;
    int unk5C;
} Ov020AiState;

extern Ov020AiState data_ov020_0227f858;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_022493c4(int player, int arg1);

int func_ov020_02248ff0(int player) {
    int total = 0;
    int i;

    data_ov020_0227f858.unk14 = 0;
    data_ov020_0227f858.unk18 = 0;
    for (i = 0; i < 5; i++) {
        func_ov020_021ca8b8(player, i)->unk14 &= ~0x200000;
        func_ov020_021ca8b8(player, i)->unk14 &= ~0x400000;
    }
    if (Ov020_CanStillEnterBattlePhase(player) != 0) {
        while (func_ov020_022493c4(player, 0) != 0) {
            func_ov020_021ca8b8(player, data_ov020_0227f858.unk48)->unk14 |=
                1 << (((func_ov020_021ca8b8(player, data_ov020_0227f858.unk48)->unk14 >> 21) & 1) ? 22 : 21);
            if (data_ov020_0227f858.unk50 != 0) {
                func_ov020_021ca8b8(player, data_ov020_0227f858.unk48)->unk0 = 0;
                data_ov020_0227f858.unk14++;
            }
            if (data_ov020_0227f858.unk54 != 0) {
                func_ov020_021ca8b8(1 - player, data_ov020_0227f858.unk4C)->unk0 = 0;
                data_ov020_0227f858.unk18++;
            }
            total += data_ov020_0227f858.unk5C;
        }
    }
    return total;
}
