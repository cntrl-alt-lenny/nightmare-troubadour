#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021b685c(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void Ov020_QueueFlipDeckTopDisplay(int player);
extern void Ov020_QueueShowTargetAtDeckTop(int player);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern void Ov020_QueueSetLifePoints(int player, int lifePoints);

int Ov020_ResolveReversalQuiz(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_Duel_DeckCount[self->player & 1].value == 0) return 0;
        if (gOv020_PlayerTypes[self->player] == 1)
            data_ov020_0227fc6c.dialogResult = 0;
        else
            func_ov020_021b685c(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 15);
        return 0x7f;
    case 0x7f:
        gOv020_Chain.resolveValue = data_ov020_0227fc6c.dialogResult;
        Ov020_RequestCardPromptWithValue(1 - self->player, self->id, data_ov020_0227fc6c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (Ov020_IsCardVisible(self->player, 13, 0) == 0) {
            Ov020_QueueFlipDeckTopDisplay(self->player);
            Ov020_QueueShowTargetAtDeckTop(self->player);
            Ov020_QueueFlipDeckTopDisplay(self->player);
        }
        return 0x7d;
    case 0x7d: {
        int id = gOv020_Duel.players[self->player & 1].deck[0].id;
        switch (gOv020_Chain.resolveValue) {
        case 0:
            if (!Card_IsMonster(id)) return 0;
            break;
        case 1:
            if (Card_GetType(id) != 0x16) return 0;
            break;
        case 2:
            if (Card_GetType(id) != 0x17) return 0;
            break;
        }
        Ov020_QueueSetLifePoints(self->player, gOv020_Duel.players[(1 - self->player) & 1].lifePoints);
        Ov020_QueueSetLifePoints(1 - self->player, gOv020_Duel.players[self->player & 1].lifePoints);
        return 0;
    }
    }
    return 0;
}
