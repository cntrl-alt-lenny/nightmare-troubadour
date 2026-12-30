#ifndef GAME_OV020_EFFECT_STEPS_H_
#define GAME_OV020_EFFECT_STEPS_H_

#include "game/card_ids.h"
#include "game/ov020_ai_cards.h"
#include "game/types.h"

/* Card IDs also select shared rules for other cards. */
enum {
    EFFECT_KEY_EQUIP_TARGET = LEGENDARY_SWORD,
    EFFECT_KEY_DECLINED = AXE_OF_DESPAIR,
    EFFECT_KEY_SET_SELF = SWARM_OF_SCARABS,
    EFFECT_KEY_EXTRA_ATTACK = BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING,
    EFFECT_KEY_ONCE_FACE_UP = SANGA_OF_THE_THUNDER,
    EFFECT_KEY_ZERO_ATTACK = SANGA_OF_THE_THUNDER,
    EFFECT_KEY_NEGATED_BACK_ROW = CARD_ID_17C2,
    EFFECT_KEY_SUMMON_TARGET = BOTTOMLESS_TRAP_HOLE
};

enum { OFF_FIELD_TRIGGER = 2 };

void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kindAndParameter, u16 value);

#endif /* GAME_OV020_EFFECT_STEPS_H_ */
