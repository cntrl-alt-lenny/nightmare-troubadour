typedef struct {
    unsigned char pad0[0x370];
    unsigned int unk370_0 : 1;
    unsigned int unk370_1 : 4;
    unsigned int unk370_5 : 4;
    int unk370_9 : 8;
    unsigned int unk370_17 : 15;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} UnkStruct_0227d0cc;

extern void func_ov011_0226a324(int row, int column, int *x, int *y, int *width, int *height);
extern void func_ov011_0226a498(UnkStruct_0227d0cc *self, int x, int y, int width, int height, int);

void func_ov011_02269ea0(UnkStruct_0227d0cc *self) {
    int x;
    int y;
    int width;
    int height;

    func_ov011_0226a324(self->unk370_1, self->unk370_5, &x, &y, &width, &height);
    switch (self->unk370_5) {
    case 0:
        break;
    case 1:
        x += self->unk370_9 % 2 * 25;
        y += self->unk370_9 / 2 * 24;
        break;
    case 2:
        if (self->unk370_9 < 2) {
            x += self->unk370_9 * 25;
        } else {
            x += (1 - (self->unk370_9 - 2) % 5) * -25;
            y += ((self->unk370_9 - 2) / 5 + 1) * 24;
        }
        break;
    case 3:
    case 4:
        y += self->unk370_9 * 24;
        break;
    }
    func_ov011_0226a498(self, x, y, width, height, 0);
    self->unk374 = x;
    self->unk378 = y;
    self->unk37c = width;
    self->unk380 = height;
}
