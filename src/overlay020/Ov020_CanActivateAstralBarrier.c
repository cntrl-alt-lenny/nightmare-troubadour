typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    int player;
    int other;
    int unk8;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;

extern int func_ov020_021bcadc(int player, int sourceId);

int Ov020_CanActivateAstralBarrier(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous != 0) {
        if (previous->id == effect->id) {
            return 0;
        }
    }
    if (effect->event == 0x12 || effect->event == 0x13) {
        if (gOv020_Battle.other == effect->player && gOv020_Battle.unk8 == 0) {
            if (func_ov020_021bcadc(gOv020_Battle.other, 0x1318) == 0) {
                return 2;
            }
        }
    }
    return effect->category == 0;
}
