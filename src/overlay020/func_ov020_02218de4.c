typedef struct {
    char pad0[0x594];
    int unk594;
    int unk598;
    char pad59c[8];
    int unk5a4[3];
} UnkState;

extern UnkState gOv020_Chain;
extern int func_ov020_02218ed0(int fusionId, int index);

void func_ov020_02218de4(void) {
    int i;

    for (i = 0; i < gOv020_Chain.unk598; i++) {
        gOv020_Chain.unk5a4[i] = func_ov020_02218ed0(gOv020_Chain.unk594, i);
    }
}
