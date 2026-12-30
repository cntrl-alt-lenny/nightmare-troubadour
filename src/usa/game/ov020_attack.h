/* Check when and where a monster may attack. */
#ifndef GAME_OV020_ATTACK_H_
#define GAME_OV020_ATTACK_H_

int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
int Ov020_CanAttackMonster(
        int player, int slot, int targetPlayer, int targetSlot, int checkRestrictions);
int Ov020_CanStillEnterBattlePhase(int player);
int Ov020_CountAttackTargets(int a, int b);
int Ov020_FilterAttackTarget(int player, int area, int index);
int func_ov020_021c018c(int player, int slot, int mode);
int func_ov020_021bf00c(int player);
int func_ov020_021c0310(int player, int slot);
int func_ov020_021bf09c(int player, int slot);
void func_ov020_021be9f8(int player, int slot);

#endif /* GAME_OV020_ATTACK_H_ */
