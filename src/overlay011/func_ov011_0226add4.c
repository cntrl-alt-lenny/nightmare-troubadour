typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xdc];
} Object;

typedef struct {
    int unk0;
    Object unk4;
    int unke0;
} Owner;

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9[0xb];
} Ov000Button;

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
    Ov000Button unk648[5];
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

typedef struct {
    int unk0[5];
} Offsets;

extern Ov011_0227da00 data_ov011_0227da00;
extern const Offsets data_ov011_0226c248;
extern int func_ov011_0226b39c(void);
extern void func_ov011_0226b214(void);
extern void func_ov000_021bb654(Object *self, int x, int y);
extern int func_ov000_021bb228(Object *obj);
extern int func_ov011_0226afc0(void);
extern void func_ov011_0226b1c8(void);
extern int func_ov011_0226b08c(u32 index);
extern void func_ov000_021bb6b4(Object *obj, u32 value);
extern int Ov000_IsFadeOver(void);
extern void func_ov000_021b64ac(Ov000Button *button);
extern void Ov000_DrawButton(Ov000Button *button);
extern int func_ov000_021bb0e0(Owner *owner);

int func_ov011_0226add4(void) {
    Ov011_0227da00 *ptr = &data_ov011_0227da00;
    u32 i;
    u32 index;

    func_ov011_0226b39c();
    if (!ptr->unkc00_16) {
        return 0;
    }
    func_ov011_0226b214();
    index = ptr->unkbfc_0;
    if (index != ptr->unkbfc_4) {
        Offsets offsets = data_ov011_0226c248;

        ptr->unkbfc_4 = index;
        func_ov000_021bb654(&ptr->unke0, 0,
                            ((ptr->unkbfc_0 * 0x1a + 0x18) << 12) + offsets.unk0[ptr->unkbfc_0]);
    }
    func_ov000_021bb228(&ptr->unk0);
    func_ov000_021bb228(&ptr->unkb20);
    func_ov000_021bb228(&ptr->unke0);
    switch (ptr->unkbfe) {
    case 0:
        if (func_ov011_0226afc0()) {
            ptr->unkbfe++;
        }
        break;
    case 1:
        ptr->unkbff++;
        if (ptr->unkbff >= 0x20) {
            func_ov011_0226b1c8();
            func_ov011_0226b08c(ptr->unkbfc_0);
            ptr->unkbfe++;
        }
        func_ov000_021bb6b4(&ptr->unke0, (ptr->unkbff & 8) != 0);
        break;
    case 2:
        break;
    }
    for (i = 0; i < 5; i++) {
        if (Ov000_IsFadeOver() && ptr->unkbfe == 0) {
            func_ov000_021b64ac(&ptr->unk648[i]);
        }
        Ov000_DrawButton(&ptr->unk648[i]);
    }
    for (i = 0; i < 5; i++) {
        func_ov000_021bb0e0(&ptr->unk1d4[i]);
    }
    for (i = 0; i < 5; i++) {
        func_ov000_021bb228(&ptr->unk6ac[i].unk0);
    }
    return 1;
}
