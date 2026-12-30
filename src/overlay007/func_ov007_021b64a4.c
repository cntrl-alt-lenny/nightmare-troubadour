typedef struct {
    char pad0[0x5fc];
    int unk5fc;
} Struct_02096fa8;

typedef struct {
    char pad0[0x18];
    int unk18;
} Struct_ov007_021b8ecc;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    char padc[0x24];
} Struct_ov007_021b8e90;

extern Struct_02096fa8 data_02096fa8;
extern Struct_ov007_021b8ecc data_ov007_021b8ecc;
extern Struct_ov007_021b8e90 data_ov007_021b8e90;

extern void func_ov007_021b6cf4(Struct_ov007_021b8e90 *arg0);
extern void func_ov007_021b7c38(Struct_ov007_021b8ecc *arg0);
extern void func_0201f2cc(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov007_021b64a4(void) {
    data_02096fa8.unk5fc += data_ov007_021b8ecc.unk18;
    func_ov007_021b6cf4(&data_ov007_021b8e90);
    func_ov007_021b7c38(&data_ov007_021b8ecc);
    func_0201f2cc();
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
