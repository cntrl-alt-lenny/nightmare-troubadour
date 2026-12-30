typedef unsigned char u8;

typedef struct {
    int unk0;
    int substep;
} Ov020AiState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

extern Ov020AiState data_ov020_0227f858;
extern Unk_0228204c data_ov020_0228204c;
extern int func_ov020_02250d90(int player);
extern int func_ov020_02255680(int player, int slot, int arg2);

int func_ov020_022555e8(void) {
    int i;
    int player = data_ov020_0228204c.unk9B0;

    switch (data_ov020_0227f858.substep) {
    case 0:
        if (func_ov020_02250d90(player) != 0) {
            return 0;
        }
        for (i = 0; i <= 4; i++) {
            if (func_ov020_02255680(player, i, 0) != 0) {
                return 0;
            }
        }
        data_ov020_0227f858.substep++;
        return 0;
    default:
        return 1;
    }
}
