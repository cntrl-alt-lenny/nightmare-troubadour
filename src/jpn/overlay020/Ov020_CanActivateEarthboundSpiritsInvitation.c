#include "../game/ov020_battle.h"

extern int Ov020_CanActivateOnOpposingAttack(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountAttackTargets(int a, int b);
extern int func_ov020_021be914(int player, int slot);

int Ov020_CanActivateEarthboundSpiritsInvitation(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateOnOpposingAttack(effect, context) != 0) {
        int targets = Ov020_CountAttackTargets(gOv020_Battle.player, gOv020_Battle.slot);
        if (targets >= 2) {
            return 1;
        }
        if (targets != 0 && func_ov020_021be914(gOv020_Battle.player, gOv020_Battle.slot) == 1) {
            return 1;
        }
    }
    return 0;
}
