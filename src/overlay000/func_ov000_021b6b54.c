typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[8];
    u16 value;
    u16 total;
    u8 page;
} Ov000Curve;

void func_ov000_021b6b54(Ov000Curve *bar) {
    int last;

    bar->value += bar->page;
    last = bar->total - bar->page;
    if (bar->value > last) {
        if (last < 0) {
            last = 0;
        }
        bar->value = last;
    }
}
