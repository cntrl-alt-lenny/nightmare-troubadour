typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[8];
    u16 value;
    u16 total;
    u8 page;
} Ov000Curve;

void func_ov000_021b6ba0(Ov000Curve *bar) {
    if (bar->value < bar->total - bar->page) {
        bar->value++;
    }
}
