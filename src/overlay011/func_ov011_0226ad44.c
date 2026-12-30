typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Object Object;

struct Object {
    char pad0[0xb8];
    void (*unkB8)(Object *);
    char padbc[0x20];
};

typedef struct {
    int unk0;
    Object unk4;
    int unke0;
} Owner;

typedef struct {
    Object unk0;
    u8 paddc[8];
} Entry;

typedef struct {
    Object unk0;
    u8 paddc[4];
    Object unke0;
    u8 pad1bc[0x18];
    Owner unk1d4[5];
    u8 pad648[0x64];
    Entry unk6ac[5];
    Object unkb20;
    u32 unkbfc_0 : 4;
    u32 unkbfc_4 : 4;
    u32 unkbfd : 8;
    u32 unkbfe : 8;
    u32 unkbff : 8;
    u32 unkc00_0 : 16;
    u32 unkc00_16 : 1;
    u32 unkc00_17 : 4;
} Ov011_0227da00;

extern Ov011_0227da00 data_ov011_0227da00;
extern int func_ov000_021bb1ec(Object *obj);
extern int func_ov000_021bb0d0(Owner *owner);

int func_ov011_0226ad44(void) {
    Ov011_0227da00 *ptr = &data_ov011_0227da00;
    Owner *owner;
    u32 i;

    if (!ptr->unkc00_16) {
        return 0;
    }
    func_ov000_021bb1ec(&ptr->unk0);
    func_ov000_021bb1ec(&ptr->unkb20);
    func_ov000_021bb1ec(&ptr->unke0);
    owner = ptr->unk1d4;
    for (i = 0; i < 5; i++, owner++) {
        func_ov000_021bb0d0(owner);
    }
    for (i = 0; i < 5; i++) {
        func_ov000_021bb1ec(&ptr->unk6ac[i].unk0);
    }
    return 1;
}
