typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov006_021be1a0;
extern int (*data_ov006_021bce20[])(void);

int func_ov006_021b94a8(void) {
    if (data_ov006_021bce20[data_ov006_021be1a0.step] != 0) {
        if (data_ov006_021bce20[data_ov006_021be1a0.step]() != 0) {
            data_ov006_021be1a0.step++;
            data_ov006_021be1a0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
