#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"

extern void func_ov020_021d5e88(int player, int slot, int faceUp);
extern void func_ov020_021ddb08(int player, u16 card);
extern void Ov020_QueueWait(int threshold);
extern int Card_GetAttack(int id);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern int Card_IsMonster(int id);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveVirusDestruction(Ov020Effect *effect) {
    int i;
    int sign;
    int id;
    int other;

    other = 1 - effect->player;
    sign = 1;
    switch (effect->id) {
    case 0x123b:
        break;
    case 0x188c:
        sign = -1;
        break;
    }

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        for (i = 0; i < 5; i++) {
            id = Ov020_GetSlot(other, i)->card.id;
            if (id != 0) {
                if (Ov020_GetSlot(other, i)->faceUp == 0) {
                    func_ov020_021d5e88(other, i, 1);
                    func_ov020_021ddb08(other, (u16)id);
                    Ov020_QueueWait(30);
                    if (sign * (Card_GetAttack(id) - 1500) >= 0) {
                        Ov020_DestroySlot(effect, other, i);
                    } else {
                        func_ov020_021d5e88(other, i, 0);
                    }
                } else if (sign * (Ov020_GetSlotAttack(other, i) - 1500) >= 0) {
                    Ov020_DestroySlot(effect, other, i);
                }
            }
        }
        gOv020_Chain.targetIndex = 0;
        return 0x7f;
    case 0x7f:
        if (gOv020_Chain.targetIndex < gOv020_HandCounts[other & 1].value) {
            u16 handId = gOv020_Duel.players[other & 1].hand[gOv020_Chain.targetIndex].id;
            func_ov020_021ddb08(other, handId);
            Ov020_QueueShowHandCard(other,
                    gOv020_Duel.players[other & 1].hand[gOv020_Chain.targetIndex].player
                    + gOv020_Duel.players[other & 1].hand[gOv020_Chain.targetIndex].index * 2);
            if (Card_IsMonster(handId) && sign * (Card_GetAttack(handId) - 1500) >= 0) {
                Ov020_DestroyHandCard(other, gOv020_Chain.targetIndex,
                        Ov020_GetCardWord(other, 0xb, gOv020_Chain.targetIndex), 1);
                return 0x7f;
            }
            gOv020_Chain.targetIndex++;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov020_QueueAddPlayerEffect(other, effect->id,
                (u16)(((u8)((data_ov020_0228204c.turnPlayer == effect->player) + 4) << 4) | 1), 0);
        return 0;
    }
    return 0;
}
