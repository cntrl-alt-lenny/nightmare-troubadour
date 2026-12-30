/* Queue and handle commands for showing cards, notices and duel results. */
#ifndef GAME_OV020_DISPLAY_COMMANDS_H_
#define GAME_OV020_DISPLAY_COMMANDS_H_

#include "game/types.h"

void Ov020_CommandFlipDeckTopDisplay(void);
void Ov020_CommandHighlightCard(void);
void Ov020_CommandMarkPosition(void);
void Ov020_CommandSendCardId(void);
void Ov020_CommandSendFlipNotice(void);
void Ov020_CommandSendScreen21(void);
void Ov020_CommandSendSummonNotice(void);
void Ov020_CommandShowActiveCardEffects(void);
void Ov020_CommandShowAttackSelection(void);
void Ov020_CommandShowBattleDamage(void);
void Ov020_CommandShowCardEffect(void);
void Ov020_CommandShowChainLink(void);
void Ov020_CommandShowCoinTosses(void);
void Ov020_CommandShowDestinyBoardLetter(void);
void Ov020_CommandShowDestinyBoardWin(void);
void Ov020_CommandShowDieRoll(void);
void Ov020_CommandShowDuelResult(void);
void Ov020_CommandShowExodiaWin(void);
void Ov020_CommandShowFinalCountdownWin(void);
void Ov020_CommandShowFriendshipScreen(void);
void Ov020_CommandShowFusion(void);
void Ov020_CommandShowFusionMaterial(void);
void Ov020_CommandShowHandCard(void);
void Ov020_CommandShowResolvingLink(void);
void Ov020_CommandShowSummon(void);
void Ov020_CommandShowTarget(void);
void Ov020_CommandShowTributeSlot(void);
void Ov020_CommandWait(void);
void Ov020_CommandWaitForTurnDisplay(void);
void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
void Ov020_QueueShowCardEffect(int player, u16 cardId);
void Ov020_QueueShowHandCard(int player, int copy);
void Ov020_QueueShowTargetAtDeckTop(int player);
void Ov020_QueueShowTargetCopy(int player, int area, int copy);
void Ov020_QueueWait(int threshold);

#endif /* GAME_OV020_DISPLAY_COMMANDS_H_ */
