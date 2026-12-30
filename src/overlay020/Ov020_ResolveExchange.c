#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int Ov020_ResolveExchange(Ov020Effect *effect) {
    Ov020CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_Duel.players[0].handCount == 0 || gOv020_Duel.players[1].handCount == 0) {
            return 0;
        }
        Ov020_RequestChooseOtherHandCard(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f:
        card = gOv020_Duel.players[(1 - effect->player) & 1].hand;
        card += data_ov020_02282a4c.unk6c;
        effect->targets[0] = card->player + card->index * 2;
        Ov020_RequestChooseOtherHandCard(1 - effect->player, effect->id, 1);
        return 0x7e;
    case 0x7e:
        card = gOv020_Duel.players[effect->player & 1].hand;
        card += data_ov020_02282a4c.unk6c;
        effect->targets[1] = card->player + card->index * 2;
        Ov020_QueueCommand(0x3e,
                ((1 - effect->player) & 1) | 0x16 | ((effect->targets[0] & 0xff) << 6),
                (effect->player & 1) | 0x16
                        | ((gOv020_HandCounts[effect->player & 1].value & 0xff) << 6),
                0);
        return 0x7d;
    case 0x7d:
        Ov020_QueueCommand(0x3e,
                (effect->player & 1) | 0x16 | ((effect->targets[1] & 0xff) << 6),
                ((1 - effect->player) & 1) | 0x16
                        | ((gOv020_HandCounts[(1 - effect->player) & 1].value & 0xff) << 6),
                0);
        return 0;
    }
    return 0;
}
