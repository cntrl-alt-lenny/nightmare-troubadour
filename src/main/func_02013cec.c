typedef struct {
    int unk0;
    int unk4;
    unsigned int unk8_0 : 4;
    unsigned int unk8_4 : 28;
} UnkStruct_020180a8;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
    int unk14;
    unsigned int unk18_0 : 1;
    unsigned int unk18_1 : 1;
    unsigned int unk18_2 : 5;
    unsigned int unk18_7 : 5;
    unsigned int unk18_12 : 20;
} UnkStruct_020138e4;

extern void *func_02019a88(void);
extern int func_02019af8(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);
extern void func_02014208(void *arg0);
extern int func_02013e5c(UnkStruct_020138e4 *a);
extern int func_02013d9c(UnkStruct_020138e4 *a);

void func_02013cec(UnkStruct_020138e4 *a) {
    int found;

    func_02019a88();
    func_02019af8();
    func_020180a8((UnkStruct_020180a8 *)a);
    a->unkc = 0;
    a->unk10_8 = 0;
    a->unk0 = 0;
    a->unk18_2 = 31;
    a->unk18_7 = 31;
    func_02014208(a);
    if (a->unk10_8 != 0) {
        return;
    }
    found = func_02013e5c(a);
    func_02013d9c(a);
    if (found == 0) {
        a->unk18_0 = 1;
    }
}
