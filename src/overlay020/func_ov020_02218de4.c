typedef struct {
    char pad0[0x594];
    int unk594;
    int unk598;
    char pad59c[8];
    int unk5a4[3];
} UnkState;

extern UnkState data_ov020_02280274;
extern int func_ov020_02218ed0(int fusionId, int index);

void func_ov020_02218de4(void) {
    int i;

    for (i = 0; i < data_ov020_02280274.unk598; i++) {
        data_ov020_02280274.unk5a4[i] = func_ov020_02218ed0(data_ov020_02280274.unk594, i);
    }
}
