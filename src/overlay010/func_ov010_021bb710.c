typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov010_021bfbe0;
extern int (*data_ov010_021bf960[])(void);

int func_ov010_021bb710(void) {
    if (data_ov010_021bf960[data_ov010_021bfbe0.step] != 0) {
        if (data_ov010_021bf960[data_ov010_021bfbe0.step]() != 0) {
            data_ov010_021bfbe0.step++;
            data_ov010_021bfbe0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
