typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 player : 1;
    u16 slot : 4;
    u16 copy : 9;
    u16 state : 2;
} Ov020PackedTarget;

typedef struct {
    u16 id;
    u16 pad2[3];
    Ov020PackedTarget packedTargets[5];
} Ov020Effect;

u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index) {
    Ov020PackedTarget *place = &effect->packedTargets[index];

    return (u8)place->player | ((u8)place->slot << 8);
}
