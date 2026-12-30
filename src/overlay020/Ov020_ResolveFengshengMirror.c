#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Card_IsSpirit(int id);
extern void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_ShowPrompt(int player, int text);

int Ov020_ResolveFengshengMirror(Ov020Effect *effect) {
    u32 i;
    u32 count;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        count = gOv020_HandCounts[(1 - effect->player) & 1].value;
        if (count == 0) {
            return 0;
        }
        for (i = 0; i < count; i++) {
            if (Card_IsSpirit(gOv020_Duel.players[(1 - effect->player) & 1].hand[i].id) != 0) {
                Ov020_RequestChooseOtherHandCard(effect->player, effect->id, 1);
                return 0x7f;
            }
            count = gOv020_Duel.players[(1 - effect->player) & 1].handCount;
        }
        return 0x64;
    case 0x7f:
        Ov020_DiscardHandCard(1 - effect->player, data_ov020_02282a4c.replyValues[0], 1);
        return 0;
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
