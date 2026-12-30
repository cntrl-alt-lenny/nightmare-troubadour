typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
} UnkStruct_021b8df4;

extern void func_ov003_021b8cd4(UnkStruct_021b8df4 *arg0, int arg1, int arg2, int arg3,
                                int *arg4, int *arg5, int *arg6);

int func_ov003_021b8df4(UnkStruct_021b8df4 *arg0, int arg1, int arg2, int arg3) {
    arg0->unk4 = arg1 << 12;
    arg0->unk8 = arg2 << 12;
    arg0->unkC = arg3 << 12;
    func_ov003_021b8cd4(arg0, arg0->unk4, arg0->unk8, arg0->unkC,
                        &arg0->unk10, &arg0->unk14, &arg0->unk18);
    return 1;
}
