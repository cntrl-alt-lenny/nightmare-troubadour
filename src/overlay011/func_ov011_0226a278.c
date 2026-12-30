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

void func_ov011_0226a278(UnkStruct_0227d0cc *self) {
    int x;
    int y;
    int width;
    int height;
    u32 row = self->unk370_1;
    u32 column = self->unk370_5;

    func_ov011_0226a324(row, column, &x, &y, &width, &height);
    if (row == 1 && column != 0) {
        y -= 3;
    }
    func_ov011_0226a498(self, x, y, width, height, 0);
    self->unk374 = x;
    self->unk378 = y;
    self->unk37c = width;
    self->unk380 = height;
}
