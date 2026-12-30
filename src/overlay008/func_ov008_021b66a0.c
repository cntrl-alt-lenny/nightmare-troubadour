typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov008_021b6f20;
extern int (*data_ov008_021b6e20[])(void);

int func_ov008_021b66a0(void) {
    if (data_ov008_021b6e20[data_ov008_021b6f20.step] != 0) {
        if (data_ov008_021b6e20[data_ov008_021b6f20.step]() != 0) {
            data_ov008_021b6f20.step++;
            data_ov008_021b6f20.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
