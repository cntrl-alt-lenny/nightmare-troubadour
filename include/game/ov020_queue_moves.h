/* Queue and handle commands that move, create, reorder or display cards. */
#ifndef GAME_OV020_QUEUE_MOVES_H_
#define GAME_OV020_QUEUE_MOVES_H_

#include "game/types.h"
#include "ov020_card_word.h"
#include "ov020_effect.h"

void Ov020_CommandCreateMonster(void);
void Ov020_CommandDeckShuffle(void);
void Ov020_CommandDestroyCard(void);
void Ov020_CommandDestroyInBattle(void);
void Ov020_CommandDrawCards(void);
void Ov020_CommandHandShuffle(void);
void Ov020_CommandMoveCardFromSlot(void);
void Ov020_CommandMoveCopy(void);
void Ov020_CommandMoveCopyAndSetSummonFlags(void);
void Ov020_CommandMoveCopyToSlot(void);
void Ov020_CommandMoveSlot(void);
void Ov020_CommandPlaceMonsterFromHand(void);
void Ov020_CommandPlaceSpellOrTrap(void);
void Ov020_CommandRemoveFromPlay(void);
void Ov020_CommandReorderDeckCard(void);
void Ov020_CommandReturnGraveToDeck(void);
void Ov020_CommandReverseDecks(void);
void Ov020_CommandSendDeckTop(void);
void Ov020_CommandShuffleMonsterSlots(void);
void Ov020_CommandSwapDecksAndGraves(void);
void Ov020_CommandSwapSlots(void);
void Ov020_CommandTributeCard(void);
/* Send both halves of the random seed with the shuffle command. */
void Ov020_QueueDeckShuffle(int player);
void Ov020_QueueDestroyCardOutsideField(
        int player, int area, int unused, const Ov020CardWord *card, int opposing);
int func_ov020_021dc4f0(int player, int count, int reason);
void Ov020_QueueFlipDeckTopDisplay(int player);
void Ov020_QueueHandShuffle(int player);
int func_ov020_021d6da8(Ov020Effect *effect, int combatant);
void Ov020_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
void Ov020_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
void Ov020_QueueMoveCopyToSlot(
        int sourcePlayer, int area, int copy, int targetPlayer, int slot, int faceUp,
        int battlePosition);
void Ov020_QueueMoveSlot(u16 source, u16 destination);
void Ov020_QueueRemoveFromPlayByHandCopy(int player, Ov020CardWord *card, int flags);
void Ov020_QueueRemoveHandCardAndCheckPenalty(int player, int handIndex);
void Ov020_QueueReorderDeckCardFromList(int player);
void Ov020_QueueReverseDecks(int reversed);
void func_ov020_021d4470(unsigned int player, unsigned int mask);
void Ov020_QueueSwapDecksAndGraves(void);
void Ov020_QueueSwapSlots(int player, u16 first, u16 second);

#endif /* GAME_OV020_QUEUE_MOVES_H_ */
