typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov008_021b5140;
extern int (*data_ov008_021b4c20[])(void);

int func_ov008_021b44d0(void) {
    if (data_ov008_021b4c20[data_ov008_021b5140.step] != 0) {
        if (data_ov008_021b4c20[data_ov008_021b5140.step]() != 0) {
            data_ov008_021b5140.step++;
            data_ov008_021b5140.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
