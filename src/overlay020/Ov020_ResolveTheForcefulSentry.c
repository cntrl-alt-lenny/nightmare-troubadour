#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 choiceOK : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 trapsProtected : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[2];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020_02282a4c data_ov020_02282a4c;

extern void func_ov020_02238e58(int player, int effectId);
extern void func_ov020_02238e74(int player, int effectId, int value);
extern void func_ov020_021d5450(int player, int index, int onTop);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveTheForcefulSentry(Ov020EffectView *effect) {
    int handPlayer = effect->targets[0] & 1;
    int index;
    int owner;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (handPlayer == effect->player) {
            func_ov020_02238e58(effect->player, effect->id);
        } else {
            func_ov020_02238e74(effect->player, effect->id, 1);
        }
        return 0x7f;
    case 0x7f:
        index = data_ov020_02282a4c.unk6c;
        owner = ((Unk_Card *)Ov020_GetCardWord(handPlayer, 0xb, index))->player;
        func_ov020_021d5450(handPlayer, index, 1);
        Ov020_QueueDeckShuffle(owner);
        return 0x64;
    default:
        return 0;
    }
}
