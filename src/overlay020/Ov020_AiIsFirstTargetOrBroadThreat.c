typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
} Ov020Effect;

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int func_02029a50(int id);

int Ov020_AiIsFirstTargetOrBroadThreat(Ov020Effect *effect, Ov020Effect *previous) {
    int target;
    u16 packed;
    u8 slot;
    int i;

    if (!previous) {
        return 0;
    }
    switch (previous->targetCount) {
    default:
        for (i = 0; i < previous->targetCount; i++) {
            target = Ov020_GetTargetSlot(previous, 0);
            packed = (u16)target;
            slot = (u8)(packed >> 8);
            if ((target & 0xff) == effect->player && slot == effect->slot) {
                return 1;
            }
            return 0;
        }
        break;
    case 0:
        if (func_02029a50(previous->id)) {
            return 1;
        }
        break;
    }
    return 0;
}
