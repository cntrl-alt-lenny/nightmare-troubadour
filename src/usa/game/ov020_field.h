#ifndef GAME_OV020_FIELD_H_
#define GAME_OV020_FIELD_H_

#include "game/types.h"
#include "ov020_duel.h"
#include "ov020_effect.h"

enum { DRAW_PHASE = 0, STANDBY_PHASE, MAIN_PHASE_1, BATTLE_PHASE, MAIN_PHASE_2, END_PHASE };

enum {
    SLOT_ATTACK_USED = 0x200000,
    SLOT_SECOND_ATTACK_USED = 0x400000,
    SLOT_POSITION_CHANGE_BLOCKED = 0x100000,
    SLOT_SET_THIS_TURN = 0x80000
};

#define DUEL gOv020_Duel
#define COPY(word) ((word).index * 2 + (word).player)
#define COPY_AT(entry) COPY(*(entry))
#define EFFECT_ACTIVE(face, flags) \
    (((face) & ~(((flags) >> 5) & 1)) & ~(((flags) >> 1) & 1))

int Ov020_HasChosenSlot(Ov020Effect *effect, int player, int slot);
int Ov020_IsSpellTrapSetBlocked(int cardId);

#endif /* GAME_OV020_FIELD_H_ */
