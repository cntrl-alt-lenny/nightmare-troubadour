#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_request_values.h"

extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Ov020_QueueEffectDraw(int player, int count);
extern void Ov020_RequestChooseHandCard(int player, int id);
extern void Ov020_QueueMoveCopyHandToDeck(int player, int handIndex, int unk);

int func_ov020_02213590(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_QueueEffectDraw(effect->player, Ov020_CountInGraveByExactId(effect->player, effect->id) + 1);
        return 0x7f;
    case 0x7f:
        if (gOv020_HandCounts[effect->player & 1].value != 0) {
            Ov020_RequestChooseHandCard(effect->player, effect->id);
        }
        return 0x7e;
    case 0x7e:
        Ov020_QueueMoveCopyHandToDeck(effect->player, data_ov020_022803cc.replyValues[0], 0);
        return 0;
    }
    return 0;
}
