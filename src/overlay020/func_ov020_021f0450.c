#include "game/ov020_battle.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020EffectView;

extern int func_ov020_021c0274(int player, int slot);

int func_ov020_021f0450(Ov020EffectView *effect) {
    if (effect->event != 0x12 && effect->event != 0x13) {
        return 0;
    }
    if (gOv020_Battle.player != 1 - effect->player) {
        return 0;
    }
    return func_ov020_021c0274(gOv020_Battle.player, gOv020_Battle.slot) != 0;
}
