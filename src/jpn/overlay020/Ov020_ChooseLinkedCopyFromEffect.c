#include "../game/ov020_prompt.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);

int Ov020_ChooseLinkedCopyFromEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];
    int copy;
    int id;
    u32 found;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        copy = Ov020_GetSlotEffectValue(effect->player, 0xb, 0x1415);
        if (copy >= 0) {
            found = Ov020_FindCard(copy);
            id = Ov020_GetCardWord((u8)found, (u8)((u16)found >> 8), (u16)(found >> 16))->id;
            Ov020_AppendEffectChoice(effect, (u16)copy);
            Ov020_QueueRemoveSlotEffect(effect->player, 0xb, effect->id, 0);
        } else {
            return -1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0227f9cc.dialogResult = 1;
        } else {
            Ov020_FormatText(text, 0x35, Card_GetName(id));
            Ov020_AskYesNo(Ov020_TextMessage(text));
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (data_ov020_0227f9cc.dialogResult != 0) {
            return 1;
        }
        return -1;
    default:
        return 1;
    }
}
