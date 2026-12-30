#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_types.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

extern int Ov020_CanActivateUltimateOffering(Ov020Effect *effect, int unused);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0224dabc(int player);
extern void func_ov020_0222c5d8(int kind);
extern int Ov020_StartSelectedSummon(int a, int b, int c);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_RequestCardPrompt(int player, int id);

int Ov020_ResolveUltimateOffering(Ov020Effect *effect, int unused) {
    int player;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (gOv020_Duel.flags & 1) {
        return 0;
    }
    if (effect->targets[2] == 0) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateUltimateOffering(effect, unused) != 2) {
            return 0x78;
        }
        Ov020_ShowPrompt(effect->player, 0x27);
        return 0x7f;
    case 0x7f:
        player = effect->player;
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dabc(player);
        } else {
            func_ov020_0222c5d8(6);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov020_0228204c.selectionDone == 0) {
            return 0x80;
        }
        if (data_ov020_0228204c.selectedAction != 4 && data_ov020_0228204c.selectedAction != 6) {
            return 0x7f;
        }
        Ov020_StartSelectedSummon(data_ov020_0228204c.selectedAction == 4 ? 1 : 0, 0, 0);
        return 0x7d;
    case 0x7d:
        if (data_ov020_0227f840.unk12_3) {
            return 0x7f;
        }
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
        return 0;
    case 0x78:
        Ov020_QueueSetHandOpen(effect->player, 1);
        Ov020_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x77;
    case 0x77:
        Ov020_QueueSetHandOpen(effect->player, 0);
        return 0;
    }
    return 0;
}
