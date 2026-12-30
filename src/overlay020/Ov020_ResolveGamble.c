#include "game/ov020_chain_state.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForCoinChoice(int text);
extern void Ov020_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov020_QueueEffectDraw(int player, int count);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveGamble(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = Ov020_Random(2);
        } else {
            Ov020_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov020_RequestCoinToss(effect->player, effect->slot, 1, data_ov020_0228204c.dialogResult == 0);
        return 0x7e;
    case 0x7e:
        if (data_ov020_02282a4c.unk6e) {
            u32 player = effect->player;
            u32 handCount = gOv020_HandCounts[player & 1].value;

            if (handCount < 5) {
                Ov020_QueueEffectDraw(player, 5 - handCount);
            }
        } else {
            Ov020_QueueAddPlayerEffect(effect->player, effect->id, 0x21, 0);
        }
        return 0xa;
    default:
        return 0;
    }
}
