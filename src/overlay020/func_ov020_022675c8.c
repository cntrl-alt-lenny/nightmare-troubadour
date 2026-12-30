typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;
extern void Touch_GetStartPoint(int *x, int *y);

int func_ov020_022675c8(int unused) {
    int x;
    int y;

    Touch_GetStartPoint(&x, &y);
    if (data_02096fa8.unk4_3) {
        return x < 0xd0;
    }
    return x >= 0x30;
}
