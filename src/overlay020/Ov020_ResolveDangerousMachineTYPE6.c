#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020EffectView;

typedef int (*Ov020SlotTest)(Ov020EffectView *effect, int player, int slot);

typedef struct {
    char pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern void Ov020_RequestDieRoll(int player, int effectId);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
extern int Ov020_QueueEffectDraw(int player, int count);
extern int Ov020_CountSlotsWhere(Ov020EffectView *effect, Ov020SlotTest test);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsSlotDestroyOpposingMonsters(Ov020EffectView *effect, int player, int slot);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(Ov020SlotTest filter);

int Ov020_ResolveDangerousMachineTYPE6(Ov020EffectView *effect) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        switch (data_ov020_02282a4c.unk6c) {
        case 1:
            Ov020_RequestDiscard(effect->player, 1, 0, 0);
            return 0;
        case 2:
            Ov020_RequestDiscard(1 - effect->player, 1, 0, 1);
            return 0;
        case 3:
            Ov020_QueueEffectDraw(effect->player, 1);
            return 0;
        case 4:
            Ov020_QueueEffectDraw(1 - effect->player, 1);
            return 0;
        case 5:
            return Ov020_CountSlotsWhere(effect, Ov020_FitsSlotDestroyOpposingMonsters) ? 0x7e : 0;
        case 6:
            Ov020_DestroySlot((Ov020Effect *)effect, effect->player, effect->slot);
            return 0;
        default:
            return 0;
        }
    case 0x7e:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsSlotDestroyOpposingMonsters);
        } else {
            Ov020_ShowPrompt(effect->player, 0x62);
            func_ov020_0222c53c(Ov020_FitsSlotDestroyOpposingMonsters);
        }
        return 0x7d;
    case 0x7d:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7e;
        }
        Ov020_DestroySlot((Ov020Effect *)effect, data_ov020_0228204c.selectedPlayer, data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
        return 0;
    default:
        return 0;
    }
}
