typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 15;
    u32 y : 9;
    u32 unk0_24 : 8;
    u8 height;
    u8 arrowHeight;
    u8 thumbHeight;
    u8 pad7;
    u16 value;
    u16 total;
    u8 page;
} Ov000Curve;

int func_ov000_021b6c60(Ov000Curve *bar) {
    int arrowHeight = bar->arrowHeight;
    int way = bar->height - 2 * arrowHeight - bar->thumbHeight;
    int product = bar->value * way;
    int last = bar->total - bar->page;

    return arrowHeight + bar->y + (product + last / 2) / last;
}
