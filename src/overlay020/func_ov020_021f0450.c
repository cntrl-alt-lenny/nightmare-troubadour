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
    int pad8[5];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern int func_ov020_021c0274(int player, int slot);

int func_ov020_021f0450(Ov020Effect *effect) {
    if (effect->event != 0x12 && effect->event != 0x13) {
        return 0;
    }
    if (gOv020_Battle.player != 1 - effect->player) {
        return 0;
    }
    return func_ov020_021c0274(gOv020_Battle.player, gOv020_Battle.slot) != 0;
}
