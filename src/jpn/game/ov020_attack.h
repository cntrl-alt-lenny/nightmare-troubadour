/* Check when and where a monster may attack. */
#ifndef GAME_OV020_ATTACK_H_
#define GAME_OV020_ATTACK_H_

int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
int Ov020_CanAttackMonster(
        int player, int slot, int targetPlayer, int targetSlot, int checkRestrictions);
int Ov020_CanStillEnterBattlePhase(int player);
int Ov020_CountAttackTargets(int a, int b);
int Ov020_FilterAttackTarget(int player, int area, int index);
int func_ov020_021c0048(int player, int slot, int mode);
int func_ov020_021beec8(int player);
int func_ov020_021c01cc(int player, int slot);
int func_ov020_021bef58(int player, int slot);
void func_ov020_021be8b4(int player, int slot);

#endif /* GAME_OV020_ATTACK_H_ */
