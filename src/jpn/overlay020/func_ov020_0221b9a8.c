#include "../game/ov020_chain_state.h"
#include "../game/ov020_request_values.h"

extern void Ov020_RequestTributeChoice(int player, u16 excludedLocation, int options);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);

int func_ov020_0221b9a8(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player;
    int slot;
    int attack;

    switch (gOv020_Chain.choiceState) {
    case 0:
        Ov020_RequestTributeChoice(effect->player, 0xffff, 0);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        player = (u8)data_ov020_022803cc.replyValues[0];
        slot = (u8)(data_ov020_022803cc.replyValues[0] >> 8);
        attack = Ov020_GetSlotAttack(player, slot) + 1;
        Ov020_TributeOwnSlot(player, slot);
        effect->choiceCount = effect->targetCount = 0;
        Ov020_AppendEffectChoice(effect, attack >> 1);
        return 1;
    }
    return 0;
}
