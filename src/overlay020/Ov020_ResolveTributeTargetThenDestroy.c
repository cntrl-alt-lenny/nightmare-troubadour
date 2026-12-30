#include "game/ov020_chain_state.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

typedef int (*Ov020SlotTest)(Ov020EffectView *effect, int player, int slot);

extern int Ov020_FitsSlotDestroyOpposingSpellTrapTarget(Ov020EffectView *effect, int player, int slot);
extern int Ov020_FitsSlotDestroyOpposingMonsters(Ov020EffectView *effect, int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int Ov020_CountSlotsWhere(Ov020EffectView *effect, Ov020SlotTest test);
extern void Ov020_BeginEventGroup(void);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(Ov020SlotTest filter);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveTributeTargetThenDestroy(Ov020EffectView *effect, Ov020EffectView *previous) {
    Ov020SlotTest test;
    int limit;
    int text;

    switch (effect->id) {
    case 0x179f:
        test = Ov020_FitsSlotDestroyOpposingMonsters;
        text = 0x62;
        limit = 1;
        break;
    case 0x17b8:
        test = Ov020_FitsSlotDestroyOpposingSpellTrapTarget;
        text = 0x8e;
        limit = 2;
        break;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80: {
        int target;
        int player, slot;

        if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) == 0) {
            break;
        }
        target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) == 0) {
            break;
        }
        if (Ov020_TributeOwnSlot(player, slot) == 0) {
            break;
        }
        return Ov020_CountSlotsWhere(effect, test) ? 0x7f : 0;
    }
    case 0x7f:
        if (Ov020_CountSlotsWhere(effect, test) == 0) {
            return 0;
        }
        Ov020_BeginEventGroup();
        gOv020_Chain.resolveValue = 0;
        return 0x7e;
    case 0x7e:
        if (gOv020_Chain.resolveValue == 0) {
            Ov020_ShowPrompt(effect->player, text);
        }
        func_ov020_0222c53c(test);
        return 0x7d;
    case 0x7d:
        if (Ov020_IsTargetPicked()) {
            Ov020_DestroySlot((Ov020Effect *)effect, data_ov020_0228204c.selectedPlayer, data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            gOv020_Chain.resolveValue++;
            return gOv020_Chain.resolveValue < limit ? 0x7e : 0x7c;
        }
        return gOv020_Chain.resolveValue ? 0x7c : 0x7e;
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
