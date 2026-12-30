typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern int Ov020_QueueEffectDraw(int player, int count);

int Ov020_ResolveDrawCards(Ov020Effect *effect, Ov020Effect *previous) {
    int count = 0;

    switch (effect->id) {
    case 0x1082:
    case 0x11c2:
    case 0x139f:
    case 0x1403:
    case 0x145a:
    case 0x1533:
    case 0x1563:
    case 0x161a:
    case 0x16cd:
    case 0x16f7:
    case 0x16fb:
        count = 1;
        break;
    case 0x1175:
    case 0x12ec:
    case 0x1353:
    case 0x1662:
    case 0x16d2:
        count = 2;
        break;
    case 0x1567:
        count = 2 - data_ov020_02281058[effect->player & 1].unk0;
        break;
    case 0x1501:
        count = 5 - data_ov020_02281058[effect->player & 1].unk0;
        break;
    case 0x1776:
        count = effect->targets[2] == 1 ? 1 : 2;
        break;
    }
    if (count > 0) {
        Ov020_QueueEffectDraw(effect->player, count);
    }
    return 0;
}
