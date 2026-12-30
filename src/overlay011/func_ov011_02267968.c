typedef struct {
    unsigned char pad0[0xdc];
} Ov000Unk;

extern char data_ov011_0227d89c[];
extern void func_ov011_0226a324(int row, int column, int *x, int *y, int *width, int *height);
extern void func_ov011_0225f2c4(Ov000Unk *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021bb654(Ov000Unk *obj, int x, int y);
/* These two are defined with (void) and pass r0 and r1 on to their callee. */
extern void func_ov000_021bb6b4(Ov000Unk *obj, unsigned int value);
extern void func_ov000_021bb5d8(Ov000Unk *obj, int value);

void func_ov011_02267968(void) {
    Ov000Unk *obj = (Ov000Unk *)data_ov011_0227d89c;
    int x;
    int y;
    int width;
    int height;

    func_ov011_0226a324(1, 0, &x, &y, &width, &height);
    func_ov011_0225f2c4(obj, 0, 0x24, 0);
    x--;
    func_ov000_021bb654(obj, x << 12, y << 12);
    func_ov000_021bb6b4(obj, 1);
    func_ov000_021bb5d8(obj, 5);
}
