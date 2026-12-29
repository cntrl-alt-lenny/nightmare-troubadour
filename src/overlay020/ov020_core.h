/* Player data, effect accessors and command declarations for overlay 20. */
#ifndef OV020_CORE_H
#define OV020_CORE_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

#ifndef M2C_CONTEXT_BUILD   /* not part of the m2c context */
#include "game/ov020_player_fields.h"
#endif
#include "game/ov020_slot_flags.h"
/* Give type inference the same queue and battle fields as their callers. */
#ifdef M2C_CONTEXT_BUILD
#include "game/ov020_duel.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_turn_view.h"
#include "game/ov020_command.h"
#include "game/ov020_battle.h"
#endif
#include "game/ov020_card_word.h"

/* Shared effect and command functions. */

#include "game/ov020_effect.h"
#include "game/ov020_screen_command.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_queue.h"
#include "game/ov020_slot_stats.h"
#include "game/ov020_activation_summon.h"
#include "game/ov020_summon_rules.h"

#include "game/ov020_player_types.h"

#include "game/ov020_prompt.h"
#include "game/ov020_queue_moves.h"
#include "game/ov020_events.h"
#include "game/ov020_duel_link.h"

#endif /* OV020_CORE_H */
