#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);

extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_GetUnusedDarkScorpionAction(int player, int area, int index);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveSummonDistinctDarkScorpions(Ov020Effect *self) {
    u32 i;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(self->player) == 0) {
            return 0;
        }
        Ov020_ShowPrompt(self->player, 0x11e);
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFreeMonsterZones(self->player) != 0) {
            i = 0;
            if (i < gOv020_HandCounts[self->player & 1].value) {
                do {
                    if (Ov020_GetUnusedDarkScorpionAction(self->player, 0xb, i) != 0) {
                        if (gOv020_PlayerTypes[self->player] == 1) {
                            func_ov020_0224dcf4(self->player, self->id, Ov020_GetUnusedDarkScorpionAction);
                        } else {
                            func_ov020_0222c5a4(Ov020_GetUnusedDarkScorpionAction);
                        }
                        return 0x7e;
                    }
                    i++;
                } while (i < gOv020_Duel.players[self->player & 1].handCount);
            }
        }
        return 0x7c;
    case 0x7e:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7c;
        }
        gOv020_Chain.resolveValue2 = data_ov020_0228204c.selectedIndex;
        return 0x7d;
    case 0x7d:
        switch (gOv020_Duel.players[self->player & 1].hand[gOv020_Chain.resolveValue2].id) {
        case 0x1531:
            self->targets[0] |= 1;
            break;
        case 0x161e:
            self->targets[0] |= 2;
            break;
        case 0x1656:
            self->targets[0] |= 4;
            break;
        case 0x1685:
            self->targets[0] |= 8;
            break;
        case 0x1686:
            self->targets[0] |= 0x10;
            break;
        }
        Ov020_StartSpecialSummonAskPosition(self->player,
                &gOv020_Duel.players[self->player & 1].hand[gOv020_Chain.resolveValue2], 1, 0);
        return 0x7f;
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
