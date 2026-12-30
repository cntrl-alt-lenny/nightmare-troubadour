#include "game/ov020_chain_state.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void Ov020_RequestShowOtherDeck(int player);
extern void *Ov020_GetCardWordByCopy(int copy);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveMagiciansCircle(Ov020Effect *self) {
    int side = data_ov020_0228204c.turnPlayer ^ gOv020_Chain.resolveValue;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue = 0;
        self->targets[0] = 0;
        self->targets[1] = 0;
        return 0x7f;
    case 0x7f:
        if (Ov020_CanSpecialSummon(side) == 0) {
            return 0x78;
        }
        if (Ov020_CountFreeMonsterZones(side) == 0) {
            return 0x78;
        }
        if (Ov020_CountListableCards(side, self->id, 0) == 0) {
            return 0x79;
        }
        Ov020_RequestCardListChoice(side, self->id, 0);
        return 0x7e;
    case 0x7e:
        self->targets[side] = data_ov020_02282a4c.unk6e;
        return 0x78;
    case 0x79:
        Ov020_RequestShowOtherDeck(1 - side);
        return 0x78;
    case 0x78:
        if (++gOv020_Chain.resolveValue < 2) {
            return 0x7f;
        }
        gOv020_Chain.resolveValue = 0;
        return 0x77;
    case 0x77:
        if (self->targets[side] != 0) {
            func_ov020_02241118(side, Ov020_GetCardWordByCopy(self->targets[side]), 1, 0, (u32)self->id << 16);
        }
        if (++gOv020_Chain.resolveValue < 2) {
            return 0x77;
        }
        return 0x6e;
    case 0x6e:
        Ov020_QueueDeckShuffle(data_ov020_0228204c.turnPlayer);
        Ov020_QueueDeckShuffle(1 - data_ov020_0228204c.turnPlayer);
        return 0;
    }
    return 0;
}
