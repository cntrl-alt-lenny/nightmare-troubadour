typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 unk2_0 : 12;
    u16 unk2_12 : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 1;
    u16 unk4_4 : 12;
} Ov020Effect;

extern int Card_IsMonster(int id);
extern u32 Card_GetIcon(int id);

int func_ov020_021dfd10(Ov020Effect *effect) {
    if (effect->unk2_12 == 2) {
        return 0;
    }
    if (effect->unk4_3 != 0) {
        return 1;
    }
    if (Card_IsMonster(effect->id) != 0) {
        return 0;
    }
    switch (Card_GetIcon(effect->id)) {
    case 2:
    case 3:
    case 4:
        return 0;
    }
    switch (effect->id) {
    case 0xfee:
        return 0;
    case 0x1102:
    case 0x1231:
    case 0x1238:
    case 0x1400:
    case 0x1514:
    case 0x159c:
        return effect->unk4_2;
    default:
        return 1;
    }
}
