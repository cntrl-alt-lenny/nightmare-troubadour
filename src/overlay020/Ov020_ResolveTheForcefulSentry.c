#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

extern Unk_02282a4c data_ov020_02282a4c;

extern void Ov020_RequestChooseHandCard(int player, int effectId);
extern void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value);
extern Unk_Card *Ov020_GetCardWord(int player, int loc, int idx);
extern void Ov020_QueueMoveCopyHandToDeck(int player, int index, int onTop);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveTheForcefulSentry(Ov020Effect *effect) {
    int handPlayer = effect->targets[0] & 1;
    int index;
    int owner;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (handPlayer == effect->player) {
            Ov020_RequestChooseHandCard(effect->player, effect->id);
        } else {
            Ov020_RequestChooseOtherHandCard(effect->player, effect->id, 1);
        }
        return 0x7f;
    case 0x7f:
        index = data_ov020_02282a4c.unk6C;
        owner = Ov020_GetCardWord(handPlayer, 0xb, index)->player;
        Ov020_QueueMoveCopyHandToDeck(handPlayer, index, 1);
        Ov020_QueueDeckShuffle(owner);
        return 0x64;
    default:
        return 0;
    }
}
