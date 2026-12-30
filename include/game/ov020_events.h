/* Record duel events and trigger the effects that respond to them. */
#ifndef GAME_OV020_EVENTS_H_
#define GAME_OV020_EVENTS_H_

#include "game/types.h"
#include "ov020_effect.h"

int Ov020_ApplyCrushCardVirus(void);
int Ov020_ApplyDeckDevastationVirus(void);
/* On a remote turn, starting or ending a group can send a link message. */
void Ov020_BeginEventGroup(void);
int Ov020_CheckEffectActivation(Ov020Effect *effect, Ov020Effect *other);
void Ov020_EndEventGroup(void);
int Ov020_MatchesArchfiendDieRoll(int id, int roll);
int func_ov020_02235870(int player, int cardId);
int func_ov020_02235964(int player, int cardId);
int Ov020_TriggerAreaEffectById(int player, int cardId);
void Ov020_TriggerControlChangeEffects(int from, int to);

int Ov020_CheckPackedEffectActivation(u32 packed, u16 copy, int value);

int func_ov020_021e04ec(u32 packed, u16 copy, int value);

#endif /* GAME_OV020_EVENTS_H_ */
