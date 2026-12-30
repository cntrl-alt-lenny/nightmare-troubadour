typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov009_021b47a0;
extern int (*data_ov009_021b4780[])(void);

int func_ov009_021b44a0(void) {
    if (data_ov009_021b4780[data_ov009_021b47a0.step] != 0) {
        if (data_ov009_021b4780[data_ov009_021b47a0.step]() != 0) {
            data_ov009_021b47a0.step++;
            data_ov009_021b47a0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
