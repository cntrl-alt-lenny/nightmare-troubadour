typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 unk2_0 : 12;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

int func_ov020_021dfee0(Ov020Effect *effect) {
    switch (effect->id) {
    case 0x1315:
    case 0x1449:
    case 0x144c:
    case 0x1452:
    case 0x1457:
        if (effect->category == 2) {
            return 0;
        }
        break;
    }
    return 1;
}
