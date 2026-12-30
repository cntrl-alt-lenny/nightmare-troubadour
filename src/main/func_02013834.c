typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
    int unk14;
    int unk18;
} UnkStruct_020138e4;

extern void *func_02019a88(void);
extern int func_020138e4(UnkStruct_020138e4 *a);

int func_02013834(void) {
    UnkStruct_020138e4 buf;

    func_02019a88();
    func_020138e4(&buf);
    return buf.unk10_8 != 0 || buf.unkc != 0;
}
