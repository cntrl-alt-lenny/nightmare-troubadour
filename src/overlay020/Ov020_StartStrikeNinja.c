#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_turn_view.h"

extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_021d4874(int player, Ov020CardWord *card, int opposing);

int Ov020_StartStrikeNinja(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_QueueAddPlayerEffect(effect->player, 0x16b8, 1, effect->copy);
        Ov020_StartMarkOncePerTurn(effect, previous);
        Ov020_ShowPrompt(effect->player, 0x56);
        gOv020_Chain.startState++;
        return 0;
    case 1:
        Ov020_OpenCardList(effect->player, 8, effect->id, 0);
        gOv020_Chain.startState++;
        return 0;
    case 2:
        for (i = 0; i < (u32)data_ov020_0228204c.dialogResult; i++) {
            func_ov020_021d4874(effect->player, Ov020_GetListCardByOrder(i + 1), 0);
        }
        return 1;
    }
    return 1;
}
