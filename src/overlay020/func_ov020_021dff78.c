typedef unsigned short u16;

typedef struct {
    u16 id;
} Ov020Effect;

int func_ov020_021dff78(Ov020Effect *effect) {
    switch (effect->id) {
    case 0x17cc:
        return 0;
    default:
        return 1;
    }
}
