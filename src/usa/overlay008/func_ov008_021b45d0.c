typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov008_021b5240;
extern int (*data_ov008_021b4d20[])(void);

int func_ov008_021b45d0(void) {
    if (data_ov008_021b4d20[data_ov008_021b5240.step] != 0) {
        if (data_ov008_021b4d20[data_ov008_021b5240.step]() != 0) {
            data_ov008_021b5240.step++;
            data_ov008_021b5240.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
