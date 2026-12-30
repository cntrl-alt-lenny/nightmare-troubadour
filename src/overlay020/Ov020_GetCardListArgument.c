typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 unk2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 targetCount : 3;
    u16 unk6;
    u16 targets[6];
    u8 unk14;
} Ov020Effect;

extern int Ov020_GetCopyCardId(int copy);
extern u32 Card_GetLevel(int id);

int Ov020_GetCardListArgument(Ov020Effect *effect) {
    switch (effect->id) {
    case 0x140b:
    case 0x15a3:
    case 0x1768:
        return effect->targets[0];
    case 0x169f:
        return Card_GetLevel(Ov020_GetCopyCardId(effect->unk14));
    case 0x17f5:
        return effect->targets[1];
    case 0x179a:
    case 0x18c5:
        return effect->copy;
    case 0x187f:
        return Ov020_GetCopyCardId(effect->unk14);
    }
    return 0;
}
