typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x54];
    void *unk54;
    int unk58;
    char pad5c[0x58];
    unsigned int unkb4_0 : 1;
    unsigned int unkb4_1 : 1;
    char padb8[0x24];
} Obj;

typedef struct {
    u8 pad0[0x32c];
    u32 unk32c_0 : 19;
    u32 unk32c_19 : 8;
    u32 unk32c_27 : 5;
    u8 unk330;
} UnkStruct_0227d6c8;

typedef struct {
    u8 pad0[0x22b0];
    void *unk22b0[1];
    u8 pad22b4[0x7c];
    u8 unk2330;
} UnkStruct_0227b6c8;

extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern Obj data_ov011_0227d0cc[];
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern void func_ov011_0226a174(Obj *objs);
extern void *func_ov000_021b90b4(void *arg);
extern void func_ov011_02268344(void);
extern void func_ov011_022679f4(void);
extern void func_ov011_022674cc(void);

void func_ov011_0226ac9c(void) {
    UnkStruct_0227b6c8 *ptr;
    int i;

    data_ov011_0227d6c8.unk32c_19 = 10;
    data_ov011_0227d6c8.unk330 = 0;
    ptr = &data_ov011_0227b6c8;
    func_ov011_0226a174(data_ov011_0227d0cc);
    for (i = 0; i < sizeof(ptr->unk22b0) / sizeof(ptr->unk22b0[0]); i++) {
        func_ov000_021b90b4(ptr->unk22b0[i]);
    }
    func_ov011_02268344();
    func_ov011_022679f4();
    if (ptr->unk2330 == 6) {
        func_ov011_022674cc();
    }
}
