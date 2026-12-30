typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov003_021b8440;
extern int (*data_ov003_021b7720[])(void);

int func_ov003_021b4514(void) {
    if (data_ov003_021b7720[data_ov003_021b8440.step] != 0) {
        if (data_ov003_021b7720[data_ov003_021b8440.step]() != 0) {
            data_ov003_021b8440.step++;
            data_ov003_021b8440.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
