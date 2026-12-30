#ifndef GAME_OV020_FIELD_H_
#define GAME_OV020_FIELD_H_

#include "ov020_areas.h"
#include "ov020_duel.h"
#include "ov020_effect.h"

enum { DRAW_PHASE = 0, STANDBY_PHASE, MAIN_PHASE_1, BATTLE_PHASE, MAIN_PHASE_2, END_PHASE };

enum {
    SLOT_ATTACK_USED = 0x400000,
    SLOT_SECOND_ATTACK_USED = 0x800000,
    SLOT_POSITION_CHANGE_BLOCKED = 0x200000,
    SLOT_SET_THIS_TURN = 0x100000
};

/* A bit of slots[PLAYER_EFFECTS].flags: this turn's Normal Summon or Set is used. */
#define PLAYER_SUMMON_USED_BIT 17

#define COPY(word) ((word).index * 2 + (word).player)
#define COPY_AT(entry) COPY(*(entry))
#define EFFECT_ACTIVE(face, flags) \
    (((face) & ~(((flags) >> 6) & 1)) & ~((((flags) >> 1) | ((flags) >> 2)) & 1))

int Ov020_HasChosenSlot(Ov020Effect *effect, u32 player, u32 slot);
int Ov020_IsSpellTrapSetBlocked(int cardId);

#endif /* GAME_OV020_FIELD_H_ */
