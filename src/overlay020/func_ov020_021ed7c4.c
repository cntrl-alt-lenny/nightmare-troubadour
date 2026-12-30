typedef unsigned short u16;

typedef struct {
    u16 id;
} Ov020Effect;

int func_ov020_021ed7c4(Ov020Effect *effect) {
    switch (effect->id) {
    case 0x15f1:
    case 0x165f:
    case 0x1661:
        return 1;
    case 0x14ea:
        return 2;
    default:
        return 0;
    }
}
