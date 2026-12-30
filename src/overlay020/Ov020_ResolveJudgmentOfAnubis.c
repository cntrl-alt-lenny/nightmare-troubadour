#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern int Ov020_ResolveNegateAndDestroyEffect(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_0222c508(Ov020SlotTest test);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_EndEventGroup(void);
extern int Ov020_FitsSlotOpposingFaceUpGroupEffect(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveJudgmentOfAnubis(Ov020Effect *effect, Ov020Effect *previous) {
    int player;
    int slot;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_ResolveNegateAndDestroyEffect(effect, previous);
        return 0x7f;
    case 0x7f:
        if (Ov020_CountSlotsWhere(effect, Ov020_FitsSlotOpposingFaceUpGroupEffect) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 1;
        } else {
            Ov020_AskYesNo(0x68);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov020_0228204c.dialogResult == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsSlotOpposingFaceUpGroupEffect);
        } else {
            func_ov020_0222c508(Ov020_FitsSlotOpposingFaceUpGroupEffect);
        }
        return 0x7d;
    case 0x7d:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7f;
        }
        player = data_ov020_0228204c.selectedPlayer;
        slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
        Ov020_BeginEventGroup();
        Ov020_DestroySlot(effect, player, slot);
        Ov020_DealEffectDamage(effect, 1 - effect->player, Ov020_GetSlotAttack(player, slot));
        Ov020_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
