#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_request_values.h"

extern int Ov020_CountMonstersInHand(int player);
extern void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value);
extern void Ov020_QueueMoveCopyHandToDeck(int player, int index, int onTop);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueSetHandOpen(int player, int open);

int Ov020_ResolveTrapDustshoot(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_HandCounts[(1 - effect->player) & 1].value == 0) {
            return 0;
        }
        if (Ov020_CountMonstersInHand(1 - effect->player) == 0) {
            return 0x64;
        }
        Ov020_RequestChooseOtherHandCard(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f: {
        int index = data_ov020_0228066c.replyValues[0];
        Ov020CardWord *card = Ov020_GetCardWord(1 - effect->player, 11, index);
        u32 owner = card->player;

        Ov020_QueueMoveCopyHandToDeck(1 - effect->player, index, 1);
        Ov020_QueueDeckShuffle(owner);
        return 0;
    }
    case 0x64:
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        Ov020_ShowPrompt(effect->player, 0x11);
        return 0x63;
    case 0x63:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
