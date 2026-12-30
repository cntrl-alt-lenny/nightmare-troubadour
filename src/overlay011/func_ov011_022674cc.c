typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x54];
    void *unk54;
    int unk58;
    char pad5c[0x58];
    unsigned int unkb4_0 : 1;
    unsigned int unkb4_1 : 1;
} Obj;

typedef struct {
    Obj unk0;
    u8 padb8[0x18];
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
} UnkStruct;

extern UnkStruct data_ov011_0227d608;
extern UnkStruct data_ov011_0227d6e4;
extern void func_ov000_021b9fdc(Obj *obj);
extern void func_ov000_021bb68c(UnkStruct *self, u32 value);

void func_ov011_022674cc(void) {
    void *obj;

    obj = &data_ov011_0227d608;
    func_ov000_021b9fdc(obj);
    func_ov000_021bb68c(obj, 0);
    obj = &data_ov011_0227d6e4;
    func_ov000_021b9fdc(obj);
    func_ov000_021bb68c(obj, 0);
}
