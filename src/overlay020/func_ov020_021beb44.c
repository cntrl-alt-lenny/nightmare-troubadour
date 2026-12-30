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
    u16 unk4 : 13;
    u16 targetCount : 3;
    u16 unk6;
    Ov020PackedTarget packedTargets[5];
} Ov020Effect;

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_IsTrapMonster(int player, int slot);

int func_ov020_021beb44(Ov020Effect *effect) {
    u32 target = Ov020_GetTargetSlot(effect, 0);
    u16 place = target;
    int player = target & 0xff;
    int slot = (place >> 8) & 0xff;

    if (effect->targetCount == 1 && (slot >= 5 || Ov020_IsTrapMonster(player, slot) != 0)) {
        return 1;
    }
    return 0;
}
