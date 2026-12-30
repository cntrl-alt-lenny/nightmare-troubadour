#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount gOv020_HandCounts[];
extern int Ov020_ResolveNegateAndDestroyEffect(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_021d4d9c(int player, void *card, int a);
extern void func_ov020_021dbd6c(int player, int cardId, int all, int opposing);
extern void Ov020_RequestShowOtherDeck(int player);

int Ov020_ResolveSpellVanishing(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_ResolveNegateAndDestroyEffect(effect, previous);
        return 0x7f;
    case 0x7f:
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        return 0x7e;
    case 0x7e: {
        int player = 1 - effect->player;
        u32 i;
        Ov020CardWord *card;
        u32 id;
        u32 count = gOv020_HandCounts[player & 1].unk0;
        Ov020Player *opponent;

        i = 0;
        if (i < count) {
            opponent = &gOv020_Duel.players[player & 1];
            id = previous->id;
            card = opponent->hand;
            do {
                if (id == card->id) {
                    func_ov020_021d4d9c(player, &opponent->hand[i], 1);
                    return 0x7e;
                }
                card++;
                i++;
            } while (i < count);
        }
        return 0x7d;
    }
    case 0x7d:
        func_ov020_021dbd6c(1 - effect->player, previous->id, 1, 1);
        return 0x7c;
    case 0x7c:
        Ov020_RequestShowOtherDeck(effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
