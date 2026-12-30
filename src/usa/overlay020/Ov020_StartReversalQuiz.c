#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_SendSlotsToGrave(Ov020Effect *effect, int mask);
extern void func_ov020_021d2c40(int player, int handIndex);

int Ov020_StartReversalQuiz(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_SendSlotsToGrave(effect, 0xffff << (effect->player << 4));
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (gOv020_HandCounts[effect->player & 1].value == 0) {
            gOv020_Chain.startState++;
            return 0;
        }
        func_ov020_021d2c40(effect->player, 0);
        return 0;
    }
    return 1;
}
