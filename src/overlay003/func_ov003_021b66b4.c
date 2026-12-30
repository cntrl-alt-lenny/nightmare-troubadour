typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov003_021ba6c0;
extern int (*data_ov003_021b9980[])(void);

int func_ov003_021b66b4(void) {
    if (data_ov003_021b9980[data_ov003_021ba6c0.step] != 0) {
        if (data_ov003_021b9980[data_ov003_021ba6c0.step]() != 0) {
            data_ov003_021ba6c0.step++;
            data_ov003_021ba6c0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
