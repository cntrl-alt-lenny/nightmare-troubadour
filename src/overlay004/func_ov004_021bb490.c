typedef struct {
    void *unk0;
    char pad4[8];
    int unkC;
    int unk10;
} Struct_021bed30;

typedef struct {
    void *unk0;
} Struct_021beda4;

typedef struct {
    int unk0;
    int unk4;
} Struct_021bedd4;

typedef struct {
    char pad0[0x5fc];
    int unk5FC;
} Struct_02096fa8;

typedef struct {
    char pad0[0x30];
    int unk30;
} SharedState;

extern Struct_021bed30 data_ov004_021bed30;
extern Struct_021beda4 data_ov004_021beda4;
extern Struct_021bedd4 data_ov004_021bedd4;
extern Struct_02096fa8 data_02096fa8;
extern SharedState gSharedState;

extern void func_020274b4(int id, int count);
extern void func_02027538(int id, int count);
extern int func_ov004_021bd154(void *handle);
extern int func_ov004_021bdaa8(Struct_021beda4 *self);
extern int func_ov004_021bdc8c(Struct_021bedd4 *self);
extern void func_0201f2cc(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov004_021bb490(void) {
    Struct_021bed30 *work = &data_ov004_021bed30;
    int state = work->unkC;

    if (state == 1) {
        int id = work->unk10;
        int rest;

        func_020274b4(id, 1);
        func_02027538(id, 1);
        rest = data_02096fa8.unk5FC - 1000;
        if (rest < 0) {
            rest = 0;
        }
        data_02096fa8.unk5FC = rest;
        gSharedState.unk30 = 0;
    } else if (state == 3) {
        gSharedState.unk30 = 1;
    } else {
        gSharedState.unk30 = 0;
    }
    func_ov004_021bd154(&data_ov004_021bed30);
    func_ov004_021bdaa8(&data_ov004_021beda4);
    func_ov004_021bdc8c(&data_ov004_021bedd4);
    func_0201f2cc();
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
