typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 pad4[8];
    u32 unk14_0 : 8;
    u32 eventPlayer : 1;
    u32 unk14_9 : 4;
    u32 unk14_13 : 1;
    u32 unk14_14 : 1;
    u32 unk14_15 : 17;
} Ov020Effect;

int Ov020_CanActivateTragedy(Ov020Effect *effect) {
    if (effect->event == 11) {
        if (effect->eventPlayer != 1 - effect->player) {
            return 0;
        }
        if (effect->unk14_14 == 0) {
            return 0;
        }
        return effect->unk14_13 != 0;
    }
    return 0;
}
