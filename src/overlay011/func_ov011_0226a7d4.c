typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xcc];
    int unkCC;
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
} UnkStruct;

typedef struct {
    u8 pad0[0x370];
    u32 unk370_0 : 1;
    u32 unk370_1 : 4;
    u32 unk370_5 : 4;
    u32 unk370_9 : 12;
    u32 unk370_21 : 4;
    u32 unk370_25 : 7;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} UnkStruct_0227d0cc;

typedef struct {
    u8 pad0[0x1a04];
    UnkStruct_0227d0cc unk1a04;
    u8 pad1d88[0x5ac];
    u32 unk2334_0 : 8;
    u32 unk2334_8 : 1;
} UnkStruct_0227b6c8;

extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern u32 func_ov000_021bb6e8(UnkStruct *self);
extern int Ov000_IsFadeOver(void);
extern int func_ov000_021bb594(void *self);
extern int func_02006590(void);
extern u32 func_ov000_021bb56c(UnkStruct *self);
extern void func_ov000_021bb700(int arg0);
extern void func_ov011_0226a278(UnkStruct_0227d0cc *self);
extern void func_ov011_022677c0(void);
extern void func_ov011_02268360(void);

void func_ov011_0226a7d4(UnkStruct *self) {
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;
    int touched;

    if (func_ov000_021bb6e8(self)) {
        return;
    }
    if (!Ov000_IsFadeOver()) {
        return;
    }
    touched = func_ov000_021bb594(self) != 0;
    if (touched) {
        if (func_02006590() && func_ov000_021bb56c(self)) {
            func_ov000_021bb700(0);
            ptr->unk1a04.unk370_1 = (u8)self->unkCC;
            ptr->unk1a04.unk370_5 = (u8)((u16)self->unkCC >> 8);
            func_ov011_0226a278(&ptr->unk1a04);
            func_ov011_022677c0();
            func_ov011_02268360();
            ptr->unk2334_8 = 1;
        }
    } else {
        func_ov000_021bb700(0);
    }
    self->unkD2_1 = (u8)touched;
}
