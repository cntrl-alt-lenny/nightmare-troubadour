typedef struct {
    void *unk0;
    void *unk4;
} UnkStruct_021be5f8;

extern int data_ov003_021bb378;

extern void func_0201efbc(void *ptr);
extern void func_ov010_021bc54c(UnkStruct_021be5f8 *arg0, int arg1);
extern int func_ov003_021b8f94(void *unused);

int func_ov010_021be5f8(UnkStruct_021be5f8 *arg0) {
    if (arg0->unk0 != 0) {
        func_0201efbc(arg0->unk0);
        arg0->unk0 = 0;
    }
    if (arg0->unk4 != 0) {
        func_0201efbc(arg0->unk4);
        arg0->unk4 = 0;
    }
    func_ov010_021bc54c(arg0, 0);
    func_ov003_021b8f94(&data_ov003_021bb378);
    return 1;
}
