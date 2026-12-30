#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 unk4_13 : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020EffectView;

typedef int (*TargetFilter)(Ov020EffectView *effect, int player, int slot);

extern int Ov020_CanActivateWithTargetsOnBothSides(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int func_ov020_022507bc(Ov020Effect *effect, int player, int unk2, int unk3, int skipSlot);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int Ov020_FitsOpponentThenOwnSlot(Ov020EffectView *effect, int player, int slot);

int Ov020_ChooseOneTargetEachSide(Ov020EffectView *effect, Ov020EffectView *previous) {
    int slot;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->unk4_13 = 0;
        if (Ov020_CanActivateWithTargetsOnBothSides((Ov020Effect *)effect, (Ov020Effect *)previous) == 0) {
            return 1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            slot = func_ov020_022507bc((Ov020Effect *)effect, 1 - effect->player, 1, 1, -1);
            if (slot < 0) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot((Ov020Effect *)effect, 1 - effect->player, slot) != 0) {
                        break;
                    }
                }
            }
            Ov020_AddTarget((Ov020Effect *)effect, 1 - effect->player, slot);
            slot = func_ov020_022507bc((Ov020Effect *)effect, effect->player, -1, -1, -1);
            if (slot < 0) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot((Ov020Effect *)effect, effect->player, slot) != 0) {
                        break;
                    }
                }
            }
            Ov020_AddTarget((Ov020Effect *)effect, effect->player, slot);
            return 1;
        }
        Ov020_ShowPrompt(effect->player, 0x94);
        func_ov020_0222c53c(Ov020_FitsOpponentThenOwnSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_ShowPrompt(effect->player, 0x95);
        func_ov020_0222c53c(Ov020_FitsOpponentThenOwnSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget((Ov020Effect *)effect, data_ov020_0228204c.selectedPlayer, data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            gOv020_Chain.choiceState++;
            return 0;
        }
        gOv020_Chain.choiceState--;
        return 0;
    default:
        return 1;
    }
}
