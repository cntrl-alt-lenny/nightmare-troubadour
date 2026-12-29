/* Pending effects move into the chain in order. Replies join it directly.
 * Each link runs Start and Choose on the way in, then Resolve in reverse order. */
#ifndef GAME_OV020_CHAIN_H_
#define GAME_OV020_CHAIN_H_

#include "ov020_card_tables.h"
#include "ov020_field.h"
#include "ov020_command_ids.h"
#include "card_ids.h"
#include "ov020_chain_state.h"

/* Shared markers can use another card's ID, even if that card is absent. */
enum {
    EFFECT_KEY_ACTIVATION = ROYAL_MAGICAL_LIBRARY, /* value is the activating copy */
    EFFECT_KEY_CHAIN_LENGTH = BLAST_ASMODIAN,
    EFFECT_KEY_TARGETED = SPIRIT_REAPER
};

enum { CARD_TYPE_SPELL = 0x16, CARD_TYPE_TRAP = 0x17 };
enum { NO_EFFECT_SLOT = 16 };

enum { QUEUE_PENDING = 0, APPEND_REPLY = 1 };
enum { SELECT_EVENT_REPLY = 4, SELECT_CHAIN_REPLY = 5, ACTION_ACTIVATE = 3 };

/* This interior label keeps the original references to the second halfword. */
typedef struct {
    u16 player : 1;
    u16 slot : 5;
    u16 : 10;
    u16 pad2[11];
} Ov020LinkLocation;

typedef int (*Ov020EffectHandler)(Ov020Effect *effect, Ov020Effect *previous);
typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
int Ov020_HasChooseEffectHandler(Ov020Effect *effect);
int Ov020_HasResolveEffectHandler(Ov020Effect *effect);
int Ov020_HasStartEffectHandler(Ov020Effect *effect);
int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);

#endif /* GAME_OV020_CHAIN_H_ */
