typedef struct {
    unsigned char pad0[0xdc];
} Ov000Unk;

extern void func_ov011_0225f2c4(Ov000Unk *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021bb654(Ov000Unk *obj, int x, int y);
/* Defined with (void); it passes r0 and r1 on to its callee. */
extern void func_ov000_021bb6b4(Ov000Unk *obj, unsigned int value);

void func_ov011_02263d24(Ov000Unk *objs, int arg1, int value, int x, unsigned int y, int width, int count, int fill) {
    int i = 0;
    int j;

    x += (width * (count - 1)) << 12;
    if (value != 0) {
        while ((value | fill) != 0 && count-- != 0) {
            int digit = value % 10;

            value /= 10;
            func_ov011_0225f2c4(&objs[i], 0, arg1, digit);
            func_ov000_021bb654(&objs[i], x, y);
            func_ov000_021bb6b4(&objs[i], 1);
            x -= width << 12;
            i++;
        }
    } else {
        while (count-- != 0) {
            func_ov011_0225f2c4(&objs[i], 0, arg1, 0);
            func_ov000_021bb654(&objs[i], x, y);
            func_ov000_021bb6b4(&objs[i], 1);
            x -= width << 12;
            i++;
            if (fill == 0) {
                break;
            }
        }
    }
    for (j = 0; j < count; j++) {
        func_ov011_0225f2c4(&objs[i], 0, arg1, 0);
        func_ov000_021bb6b4(&objs[i++], 0);
    }
}
