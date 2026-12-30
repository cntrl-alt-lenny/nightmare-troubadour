typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0xe4];
    u8 unke4;
    char pade5[3];
} Ov000Unk;

typedef struct {
    char pad0[0x3f50];
    Ov000Unk unk3f50[0x6e];
    char pada300[0x64];
    int unka364;
} UnkOv001;

extern UnkOv001 data_ov001_022631e8;
/* The definition is a bare forwarder; its callers pass an object and a value. */
extern void func_ov000_021bb6b4(Ov000Unk *obj, unsigned int value);

void func_ov001_02262070(void) {
    UnkOv001 *work = &data_ov001_022631e8;
    u32 i;

    for (i = 0; i < 0x6e; i++) {
        work->unk3f50[i].unke4 = 1;
        func_ov000_021bb6b4(&work->unk3f50[i], 0);
    }
    work->unka364 = 0;
}
