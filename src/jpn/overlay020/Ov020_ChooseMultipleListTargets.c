#include "../game/ov020_prompt.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetListCardByOrder(int index);
extern void Ov020_SelectListCardByOrder(int index);
extern int func_ov020_021b7c9c(void);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);

int Ov020_ChooseMultipleListTargets(Ov020Effect *effect, Ov020Effect *previous) {
    char prompt[256];
    int listMode;
    int message = 0x37;
    Ov020CardWord *chosen;

    switch (effect->id) {
    case 0x1359:
        listMode = 0x2a;
        break;
    case 0x16d6:
        listMode = 8;
        message = 0x116;
        break;
    case 0x148b:
    case 0x1714:
    case 0x17f1:
        listMode = 8;
        break;
    case 0x1630:
    case 0x16a8:
    case 0x17f7:
        message = 0x5e;
        listMode = 8;
        break;
    }
    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (!func_ov020_022293b0(effect, previous)) {
            return 1;
        }
        /* The format is a message number here. */
        Ov020_FormatDialogNumber(prompt, (const char *)message, listMode - 6);
        Ov020_ShowPrompt(effect->player, Ov020_TextMessage(prompt));
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        Ov020_OpenCardList(effect->player, listMode, effect->id, 0);
        gOv020_Chain.choiceState++;
        gOv020_Chain.handlerState = 0;
        return 0;
    case 2:
        if (gOv020_Chain.handlerState++ < (u32)data_ov020_0227f9cc.dialogResult) {
            chosen = Ov020_GetListCardByOrder(gOv020_Chain.handlerState);
            Ov020_SelectListCardByOrder(gOv020_Chain.handlerState);
            Ov020_QueueShowTargetCopy(chosen->player, func_ov020_021b7c9c(),
                    chosen->player + chosen->index * 2);
            Ov020_AppendEffectChoice(effect, chosen->player + chosen->index * 2);
            return 0;
        }
        gOv020_Chain.choiceState++;
        return 0;
    }
    return 1;
}
