typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 unk2_0 : 1;
    u16 unk2_1 : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 2;
    u16 unk2_14 : 2;
    u16 unk4;
    u16 unk6;
    u16 unk8[3];
} Ov020Effect;

extern int func_020292d0(int id);

int func_ov020_021bec00(Ov020Effect *effect) {
    switch (func_020292d0(effect->id)) {
    case 1:
        return 1;
    case 2:
        switch (effect->id) {
        case 0x133b:
        case 0x1449:
        case 0x144c:
        case 0x1452:
        case 0x1457:
        case 0x1549:
        case 0x179a:
            return effect->unk2_12 == 2;
        case 0x1534:
        case 0x187f:
            return effect->unk2_12 == 1;
        case 0x1686:
            return effect->unk8[2] == 2;
        }
        break;
    }
    return 0;
}
