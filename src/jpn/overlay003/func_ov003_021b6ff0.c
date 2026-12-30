typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov003_021b9114;
extern int (*data_ov003_021b7894[])(void);

int func_ov003_021b6ff0(void) {
    if (data_ov003_021b7894[data_ov003_021b9114.step] != 0) {
        if (data_ov003_021b7894[data_ov003_021b9114.step]() != 0) {
            data_ov003_021b9114.step++;
            data_ov003_021b9114.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
