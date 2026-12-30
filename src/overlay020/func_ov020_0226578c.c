typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;
extern unsigned short *G2S_GetBG1ScrPtr(void);

void func_ov020_0226578c(void *arg0, int index) {
    u16 *src;
    u16 *dest;
    int y;
    int x;

    if ((u32)index > 5) {
        src = G2S_GetBG1ScrPtr() + 26 * 32;
    } else {
        src = G2S_GetBG1ScrPtr() + (index / 3 * 2 + 28) * 32 + index % 3 * 10;
    }
    dest = G2S_GetBG1ScrPtr() + 10 * 32 + 14;
    if (data_02096fa8.unk4_3) {
        dest -= 6;
    }
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 10; x++) {
            dest[y * 32 + x] = src[y * 32 + x];
        }
    }
}
