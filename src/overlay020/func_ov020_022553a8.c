typedef unsigned char u8;

typedef struct {
    int step;
    int substep;
    int unk8;
    u8 padC[0x40 - 0xc];
    int unk40;
} Ov020AiState;

extern Ov020AiState data_ov020_0227f858;
extern int (*data_ov020_0227e758[])(void);

int func_ov020_022553a8(void) {
    if (data_ov020_0227e758[data_ov020_0227f858.step] != 0) {
        if (data_ov020_0227e758[data_ov020_0227f858.step]() != 0) {
            data_ov020_0227f858.substep = 0;
            data_ov020_0227f858.unk8 = 0;
            data_ov020_0227f858.step++;
        }
        return 0;
    }
    return 1;
}
