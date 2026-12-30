#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"

extern const int data_ov020_022743bc[];
extern const int data_ov020_022743c4[];
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_0223efb8(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int Ov020_ResolveSummonSheepOrLambTokens(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count = 0;
    const int *cards = 0;

    switch (effect->id) {
    case 0x12d2:
        cards = data_ov020_022743c4;
        count = 4;
        break;
    case 0x1710:
        cards = data_ov020_022743bc;
        count = 2;
        break;
    }
    if (!effect->effectNegated) {
        switch (gOv020_Chain.resolveResult) {
        case 0x80:
            if (Ov020_CountFreeMonsterZones(effect->player) < count) {
                return 0;
            }
            if (Ov020_CanSpecialSummon(effect->player) == 0) {
                return 0;
            }
            if ((Ov020_GetSlot(effect->player, 0xb)->flags >> 16) & 1) {
                return 0;
            }
            Ov020_BeginEventGroup();
            gOv020_Chain.resolveValue = 0;
            return 0x7f;
        case 0x7f:
            if (gOv020_Chain.resolveValue >= count) {
                return 0x7e;
            } else {
                Ov020CardWord record = {0};

                record.id = cards[gOv020_Chain.resolveValue];
                record.player = effect->player;
                func_ov020_0223efb8(effect->player, &record, 1, 1, 1);
            }
            gOv020_Chain.resolveValue++;
            return 0x7f;
        case 0x7e:
            Ov020_EndEventGroup();
            break;
        }
    }
    Ov020_QueueSetPlayerFlag(effect->player, 0x14, 1);
    Ov020_QueueSetPlayerFlag(effect->player, 0x15, 1);
    return 0;
}
