typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov009_021b6940;
extern int (*data_ov009_021b6920[])(void);

int func_ov009_021b6640(void) {
    if (data_ov009_021b6920[data_ov009_021b6940.step] != 0) {
        if (data_ov009_021b6920[data_ov009_021b6940.step]() != 0) {
            data_ov009_021b6940.step++;
            data_ov009_021b6940.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
