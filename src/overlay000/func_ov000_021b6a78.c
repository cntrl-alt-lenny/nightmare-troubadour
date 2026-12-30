typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 6;
    u32 x : 9;
    u32 y : 9;
    u32 width : 8;
    u8 height;
    u8 arrowHeight;
    u8 thumbHeight;
    u8 pad7;
    u16 value;
    u16 total;
    u8 page;
} Ov000Curve;

extern int func_ov000_021b6c60(Ov000Curve *bar);

int func_ov000_021b6a78(Ov000Curve *bar, u32 x, u32 y) {
    int thumbY = func_ov000_021b6c60(bar);

    if (x >= bar->x && x < bar->x + bar->width && y >= bar->y && y < bar->y + bar->height) {
        if (y < bar->y + bar->arrowHeight) {
            return 1;
        }
        if ((int)y < thumbY) {
            return 2;
        }
        if ((int)y < thumbY + bar->thumbHeight) {
            return 3;
        }
        if (y < bar->y + bar->height - bar->arrowHeight) {
            return 4;
        }
        return 5;
    }
    return -1;
}
