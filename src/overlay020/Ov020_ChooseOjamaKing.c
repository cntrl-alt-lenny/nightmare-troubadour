#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_0222c508(Ov020SlotTest test);
extern void func_ov020_0222c53c(Ov020SlotTest test);
extern void func_ov020_021d45ec(int player, int area);
extern int Ov020_FitsUnusedOpponentMonsterZone(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseOjamaKing(Ov020Effect *effect) {
    int player, slot;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (Ov020_CountSlotsWhere(effect, Ov020_FitsUnusedOpponentMonsterZone) == 0) {
            return -1;
        }
        Ov020_ShowPrompt(effect->player, 0x9b);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsUnusedOpponentMonsterZone);
        } else {
            func_ov020_0222c508(Ov020_FitsUnusedOpponentMonsterZone);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
    case 4:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsUnusedOpponentMonsterZone);
        } else {
            func_ov020_0222c53c(Ov020_FitsUnusedOpponentMonsterZone);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov020_IsTargetPicked() != 0) {
            player = data_ov020_0228204c.selectedPlayer;
            slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
            func_ov020_021d45ec(player, slot);
            Ov020_AppendEffectChoice(effect, (u16)((u8)player | ((u8)slot << 8)));
            if (Ov020_CountSlotsWhere(effect, Ov020_FitsUnusedOpponentMonsterZone) == 0) {
                return 1;
            }
            gOv020_Chain.choiceState++;
            return 0;
        }
        if (effect->choiceCount != 0) {
            return 1;
        }
        gOv020_Chain.choiceState--;
        return 0;
    }
    return 1;
}
