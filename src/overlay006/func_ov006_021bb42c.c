typedef unsigned int u32;

typedef struct {
    void *unk0;
    char pad4[0x14];
    int unk18;
    int unk1C;
    int unk20;
    char pad24[0x2c];
    int unk50;
} UnkStruct;

typedef struct {
    void *unk0;
} UnkStruct2;

typedef struct {
    char pad0[0x30];
    int unk30;
} SharedState;

extern UnkStruct data_ov006_021c0370;
extern UnkStruct2 data_ov006_021c03f4;
extern u32 data_02097c34[];
extern SharedState gSharedState;

extern void func_02011fa4(int id, int value);
extern int func_ov006_021be6b8(UnkStruct *self);
extern int func_ov006_021beffc(UnkStruct2 *self);
extern void func_0201f2cc(void);
extern void func_02026db4(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov006_021bb42c(void) {
    if (data_ov006_021c0370.unk18 == 1) {
        int id = data_ov006_021c0370.unk1C;
        int value = data_ov006_021c0370.unk20;

        func_02011fa4(id, (data_02097c34[id / 32] & (1 << (id % 32))) ? 0 : value + 1);
        gSharedState.unk30 = 1;
    } else {
        gSharedState.unk30 = 0;
    }
    func_ov006_021be6b8(&data_ov006_021c0370);
    func_ov006_021beffc(&data_ov006_021c03f4);
    func_0201f2cc();
    func_02026db4();
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
