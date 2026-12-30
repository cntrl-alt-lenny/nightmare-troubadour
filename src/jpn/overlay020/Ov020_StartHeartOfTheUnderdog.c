#include "../game/ov020_prompt.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_event_detail.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov020_GetCopyCardId(int copy);
extern int Card_GetFrame(int id);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_QueueShowHandCard(int player, int copy);

int Ov020_StartHeartOfTheUnderdog(Ov020Effect *effect, Ov020Effect *previous) {
    char text[0x100];
    u32 i;
    Ov020EventDetail *detail;

    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_QueueSetSlotFlag(effect->player, effect->slot, 4, 0);
        if (func_ov020_022293b0(effect, previous) == 0) {
            return -1;
        }
        for (i = 0; i < gOv020_Chain.eventCount; i++) {
            if (gOv020_Chain.events[i] == 0x19) {
                detail = &gOv020_Chain_EventDetails[i];
                if (detail->player == effect->player && Card_GetFrame(Ov020_GetCopyCardId(detail->copy)) == 0 &&
                    Ov020_FindInHand(effect->player, detail->copy) >= 0) {
                    effect->targets[0] = detail->copy;
                    gOv020_Chain.startState++;
                    return 0;
                }
            }
        }
        return -1;
    case 1:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0227f9cc.dialogResult = 1;
        } else {
            Ov020_FormatText(text, 0xfa, Card_GetName(effect->id));
            Ov020_AskYesNo(Ov020_TextMessage(text));
        }
        gOv020_Chain.startState++;
        return 0;
    case 2:
        if (data_ov020_0227f9cc.dialogResult == 0) {
            return -1;
        }
        Ov020_QueueShowHandCard(effect->player, effect->targets[0]);
        gOv020_Chain.startState++;
        return 0;
    }
    return 1;
}
