/* Pending effects move into the chain in order. Replies join it directly.
 * Each link runs Start and Choose on the way in, then Resolve in reverse order. */
#ifndef GAME_OV020_CHAIN_H_
#define GAME_OV020_CHAIN_H_

#include "game/ov020_effect.h"
#include "game/types.h"
#include "ov020_card_tables.h"
#include "ov020_chain_state.h"

enum { CARD_TYPE_SPELL = 0x16, CARD_TYPE_TRAP = 0x17 };
enum { NO_EFFECT_SLOT = 16 };

enum { SELECT_EVENT_REPLY = 4, SELECT_CHAIN_REPLY = 5, ACTION_ACTIVATE = 3 };

#define EFFECTS gOv020_Chain

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
int Ov020_GetChainReplyActionMask(Ov020Effect *previousLink, int player, int area, u32 index);
int Ov020_HasChooseEffectHandler(Ov020Effect *effect);
int Ov020_HasResolveEffectHandler(Ov020Effect *effect);
int Ov020_HasStartEffectHandler(Ov020Effect *effect);
int Ov020_IsActivationTimingAllowed(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);

#endif /* GAME_OV020_CHAIN_H_ */
