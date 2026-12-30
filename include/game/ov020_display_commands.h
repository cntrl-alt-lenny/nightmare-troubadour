/* Queue and handle commands for showing cards, notices and duel results. */
#ifndef GAME_OV020_DISPLAY_COMMANDS_H_
#define GAME_OV020_DISPLAY_COMMANDS_H_

void Ov020_CommandFlipDeckTopDisplay(void);
void Ov020_CommandMarkPosition(void);
void Ov020_CommandSendCardId(void);
void Ov020_CommandShowBattleDamage(void);
void Ov020_CommandShowDestinyBoardLetter(void);
void Ov020_CommandShowExodiaWin(void);
void Ov020_CommandShowFinalCountdownWin(void);
void Ov020_CommandShowHandCard(void);
void Ov020_CommandShowResolvingLink(void);
void Ov020_CommandWait(void);
void Ov020_CommandWaitForTurnDisplay(void);
void Ov020_QueueShowActiveCardEffects(int player, int cardId);
void Ov020_QueueShowCardEffect(int player, int cardId);
void Ov020_QueueShowHandCard(int player, int copy);
void Ov020_QueueShowTargetAtDeckTop(int player);
void Ov020_QueueShowTargetCopy(int player, int area, int copy);
void Ov020_QueueWait(int threshold);

#endif /* GAME_OV020_DISPLAY_COMMANDS_H_ */
