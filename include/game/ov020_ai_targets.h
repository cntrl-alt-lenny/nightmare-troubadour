/* Choose cards, slots and tributes for the computer player. */
#ifndef GAME_OV020_AI_TARGETS_H_
#define GAME_OV020_AI_TARGETS_H_

#include "game/types.h"
#include "ov020_ai_filter.h"
#include "ov020_effect.h"

int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int policy);
int Ov020_AiChooseOneListCard(int player, int effectId, int filter);
int Ov020_AiCountPriorityMonsterTargets(Ov020Effect *effect, int player, int unused2);
int Ov020_AiFindExchangeCard(int opponentPlayer);
int Ov020_AiFindFallbackTribute(int player, int forSummon);
int Ov020_AiFindPreferredTribute(int player, int forSummon);
int Ov020_AiFindUnselectedCardById(int cardId);
int Ov020_AiFindUnselectedCardByOwnerAndId(u32 owner, u32 cardId);
int Ov020_AiGetTargetMask(Ov020AiFilter filter);
unsigned int Ov020_AiGetTributeMask(int player, int forSummon);
int Ov020_AiHasCardInHandOrField(int player, int cardId);
int Ov020_AiHasDiscardCandidate(int player);
int Ov020_AiIsListCardSelected(int index);
int Ov020_AiPickEquipTarget(Ov020Effect *effect, int player, int exclude, int allowFallback);
int Ov020_AiPickFallbackTributeFromMask(int player, int forSummon, u32 mask);
int Ov020_AiPickPreferredTributeFromMask(int player, int forSummon, u32 mask);
int Ov020_AiPickRandomListCardExceptId(u32 excludedId);
int Ov020_AiPickRandomSlot(int player, unsigned int mask);
int Ov020_AiScoreFaceDownFlipMonster(int player, int slotIndex);
int Ov020_AiScoreFaceUpFlipMonster(int player, int slot);
int Ov020_AiWantsOpponentForTribute(Ov020Effect *effect, Ov020Effect *unusedPrevious);

#endif /* GAME_OV020_AI_TARGETS_H_ */
