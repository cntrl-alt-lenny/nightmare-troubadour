typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov003_021b8620;
extern int (*data_ov003_021b78e0[])(void);

int func_ov003_021b4614(void) {
    if (data_ov003_021b78e0[data_ov003_021b8620.step] != 0) {
        if (data_ov003_021b78e0[data_ov003_021b8620.step]() != 0) {
            data_ov003_021b8620.step++;
            data_ov003_021b8620.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
