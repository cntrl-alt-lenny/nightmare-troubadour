#include "../game/ov020_chain.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_FitsSlotDestroyOpposingMonsters(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsSlotDestroyOpposingSpellTrapTarget(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c23c8(int player, int cardId);
extern int func_ov020_021eadfc(int id, int index);
extern void func_ov020_021b675c(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);
extern int Ov020_QueueEffectDraw(int player, int count);

int Ov020_ResolveFuhRinKaZan(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    int mask, side;
    int a, b, c, d;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        mask = 0;
        if (Ov020_CountSlotsWhere(self, Ov020_FitsSlotDestroyOpposingMonsters)) mask |= 1;
        if (Ov020_CountSlotsWhere(self, Ov020_FitsSlotDestroyOpposingSpellTrapTarget)) mask |= 2;
        side = self->player;
        if (gOv020_HandCounts[(1 - side) & 1].value) mask |= 4;
        if (gOv020_Duel_DeckCount[side & 1].value >= 2) {
            if (data_ov020_0227f9cc.phase == 0 || func_ov020_021c23c8(1 - side, 0x178b) == 0) mask |= 8;
        }
        if (!mask) return 0;
        a = func_ov020_021eadfc(self->id, 0);
        b = func_ov020_021eadfc(self->id, 1);
        c = func_ov020_021eadfc(self->id, 2);
        d = func_ov020_021eadfc(self->id, 3);
        func_ov020_021b675c(0x103, a, b, c, d, mask);
        return 0x7f;
    case 0x7f:
        Ov020_RequestCardPromptWithValue(1 - self->player, self->id, data_ov020_0227f9cc.dialogResult);
        return 0x7e;
    case 0x7e:
        switch (data_ov020_0227f9cc.dialogResult) {
        case 0:
            Ov020_DestroySlots((Ov020Effect *)self, func_ov020_02229618(self, Ov020_FitsSlotDestroyOpposingMonsters));
            break;
        case 1:
            Ov020_DestroySlots((Ov020Effect *)self, func_ov020_02229618(self, Ov020_FitsSlotDestroyOpposingSpellTrapTarget));
            break;
        case 2:
            Ov020_RequestRandomDiscard(1 - self->player, 1, 2);
            break;
        case 3:
            Ov020_QueueEffectDraw(self->player, 2);
            break;
        }
        return 0;
    }
    return 0;
}
