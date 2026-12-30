typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 slot : 4;
    u16 copy : 9;
    u16 state : 2;
} Ov020PackedTarget;

typedef struct {
    u16 id;
    u16 unk2;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 unk6;
    Ov020PackedTarget packedTargets[5];
} Ov020Effect;

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);

int func_ov020_021beba8(Ov020Effect *effect) {
    if (effect->targetCount == 1) {
        int location = Ov020_GetTargetSlot(effect, 0);
        u8 slot = (u8)((u16)location >> 8);

        if (slot <= 4) {
            return 1;
        }
    }
    return 0;
}
