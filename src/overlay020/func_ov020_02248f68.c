typedef unsigned char u8;

typedef struct {
    u8 pad0[0x40];
    int unk40;
} Ov020AiState;

extern Ov020AiState data_ov020_0227f858;
extern int data_ov020_0227f890;
extern int func_ov020_022496a8(int player, int attackerSlot, int checkCost, int *attack, int mandatory);

int func_ov020_02248f68(int player, int attackerSlot, int mandatory) {
    return data_ov020_0227f858.unk40 = func_ov020_022496a8(player, attackerSlot, 1, &data_ov020_0227f890, mandatory);
}
