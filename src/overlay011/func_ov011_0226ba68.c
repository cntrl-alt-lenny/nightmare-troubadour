typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CellAnimation CellAnimation;

typedef struct {
    char pad0[8];
    CellAnimation **unk8;
} Object;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u8 pad4[2];
    u8 unk6;
    u8 unk7;
    u8 unk8;
} Ov000Item;

typedef struct {
    u8 pad0[0x1bc];
    Object unk1bc;
    u8 pad1c8[0xa34];
    u32 unkbfc_0 : 4;
    u32 unkbfc_4 : 4;
    u32 unkbfd : 8;
    u32 unkbfe : 8;
    u32 unkbff : 8;
} Ov011_0227da00;

extern Ov011_0227da00 data_ov011_0227da00;
extern void func_ov000_021baff0(Object *obj, int index, int frame);
extern void func_ov000_021bafcc(Object *obj, int index, int active);

int func_ov011_0226ba68(Ov000Item *item) {
    Ov011_0227da00 *ptr = &data_ov011_0227da00;
    int selected = 0;
    Object *obj;

    if (item->unk0_3 == 1 || ptr->unkbfc_0 == item->unk8) {
        selected = 1;
    }
    obj = &ptr->unk1bc;
    if (selected) {
        ptr->unkbfc_0 = item->unk8;
    } else {
        func_ov000_021baff0(obj, item->unk6, 0);
    }
    if (item->unk7 != 0xff) {
        func_ov000_021baff0(obj, item->unk6, item->unk7);
    } else {
        int active = 0;

        if (selected) {
            active = 1;
        }
        func_ov000_021bafcc(obj, item->unk6, active);
    }
    return 0;
}
