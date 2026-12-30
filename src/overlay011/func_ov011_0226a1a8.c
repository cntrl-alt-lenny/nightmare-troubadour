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
    u32 unk370_9 : 12;
    u32 unk370_21 : 4;
    u32 unk370_25 : 7;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} UnkStruct_0227d0cc;

extern void func_ov011_0226a324(int row, int column, int *x, int *y, int *width, int *height);
extern void func_ov011_0226a498(UnkStruct_0227d0cc *self, int x, int y, int width, int height, int);
extern void func_ov011_0226a278(UnkStruct_0227d0cc *self);
extern void func_ov000_021bb6b4(Ov000Unk *obj, unsigned int value);

void func_ov011_0226a1a8(UnkStruct_0227d0cc *self) {
    u32 i;
    int x;
    int y;
    int width;
    int height;

    self->unk370_21 = 15;
    func_ov011_0226a324(6, 0, &x, &y, &width, &height);
    func_ov011_0226a498(self, x, y, width, height, 1);
    func_ov011_0226a278(self);
    for (i = 0; i < 4; i++) {
        func_ov000_021bb6b4(&self->unk0[i], 0);
    }
}
