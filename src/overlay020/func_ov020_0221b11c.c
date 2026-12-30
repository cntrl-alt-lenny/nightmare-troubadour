#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern int func_ov020_021eea6c(Ov020Effect *effect);
extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_FindFreeSpellZone(int player);
extern int Ov020_AiPickEquipTarget(Ov020Effect *effect, int player, int excludedSlot, int unk3);
extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0222c53c(TargetFilter filter);

int func_ov020_0221b11c(Ov020Effect *effect) {
    char prompt[256];
    int slot;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (func_ov020_021eea6c(effect)) {
            Ov020_ShowPrompt(effect->player, 0x107);
            return -1;
        }
        if (Ov020_FindFreeSpellZone(effect->player) == -1) {
            return -1;
        }
        if (Ov020_CountFittingSlots(effect) == 0) {
            return -1;
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            slot = Ov020_AiPickEquipTarget(effect, 1 - effect->player, -1, 1);
            if (slot < 0) {
                return -1;
            }
            if (Ov020_GetSlot(1 - effect->player, slot)->card.id == 0x13c3) {
                return -1;
            }
            if (func_ov020_021bce70(1 - effect->player, slot, 0x1660)) {
                return -1;
            }
            Ov020_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        Ov020_FormatText(prompt, 0x42, Card_GetName(effect->id));
        Ov020_AskYesNo((int)prompt);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        if (data_ov020_0228204c.dialogResult == 0) {
            return -1;
        }
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        if (Ov020_IsTargetPicked() == 0) {
            gOv020_Chain.choiceState = 1;
            return 0;
        }
        Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
        gOv020_Chain.choiceState++;
        return 0;
    }
    return 1;
}
