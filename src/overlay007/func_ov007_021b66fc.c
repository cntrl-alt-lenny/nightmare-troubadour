typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov007_021b8e40;
extern int (*data_ov007_021b7e20[])(void);

int func_ov007_021b66fc(void) {
    if (data_ov007_021b7e20[data_ov007_021b8e40.step] != 0) {
        if (data_ov007_021b7e20[data_ov007_021b8e40.step]() != 0) {
            data_ov007_021b8e40.step++;
            data_ov007_021b8e40.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
