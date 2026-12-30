typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xdc];
} Ov000Unk;

typedef struct {
    Ov000Unk unk0[4];
    u32 unk370_0 : 1;
    u32 unk370_1 : 4;
    u32 unk370_5 : 4;
    u32 unk370_9 : 8;
    u32 unk370_17 : 4;
    u32 unk370_21 : 4;
    u32 unk370_25 : 7;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} UnkStruct_0227d0cc;

extern void func_ov011_0225f2c4(Ov000Unk *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021bb654(Ov000Unk *obj, int x, int y);
extern void func_ov000_021bb36c(Ov000Unk *obj, int x, int y);
/* Defined with (void); it passes r0 and r1 on to its callee. */
extern void func_ov000_021bb6b4(Ov000Unk *obj, u32 value);
extern void func_ov000_021bb68c(Ov000Unk *obj, u32 value);

void func_ov011_0225fa74(UnkStruct_0227d0cc *self, int x, int y, int width, int height, int arg5)
{
    Ov000Unk *obj = self->unk0;
    int i;
    int base = 0x1a - (self->unk370_17 & 1) * 4;

    for (i = 0; i < sizeof(self->unk0) / sizeof(self->unk0[0]); i++, obj++, base++) {
        if (self->unk370_17 != self->unk370_21) {
            func_ov011_0225f2c4(obj, 0, base, 0);
        }
        if (arg5) {
            func_ov000_021bb654(obj, (x + width * (i % 2)) << 12, (y + height * (i / 2)) << 12);
        } else {
            func_ov000_021bb36c(obj, (x + width * (i % 2)) << 12, (y + height * (i / 2)) << 12);
        }
        func_ov000_021bb6b4(obj, 1);
        func_ov000_021bb68c(obj, 1);
    }
    self->unk370_21 = self->unk370_17;
}
