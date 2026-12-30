typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov007_021b6d60;
extern int (*data_ov007_021b5d40[])(void);

int func_ov007_021b4644(void) {
    if (data_ov007_021b5d40[data_ov007_021b6d60.step] != 0) {
        if (data_ov007_021b5d40[data_ov007_021b6d60.step]() != 0) {
            data_ov007_021b6d60.step++;
            data_ov007_021b6d60.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
