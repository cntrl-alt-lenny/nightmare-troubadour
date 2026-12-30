/* A lasting effect belongs to a field slot, a saved battle slot or a card copy. */
#ifndef GAME_OV020_EFFECTS_H_
#define GAME_OV020_EFFECTS_H_

#include "ov020_battle.h"

enum { FIRST_LINK_KIND = 6, FIRST_ATTACHMENT_KIND = 10, CAPTURE_LINK = 13 };
#define NO_LINK 0xffff

/* Some loops advance from the player base, keeping the slot offset in each load. */
#define CURSOR_SLOT(cursor) (*(Ov020Slot *)((char *)(cursor) + 0x30))
#define ROW_BYTES(player) ((char *)&DUEL.players[(player) & 1])

int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);

Ov020Node *Ov020_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov020Node *, void *), void *context);
int Ov020_KeepLowestSteelScorpionValue(Ov020Node *node, void *context);
int Ov020_QueueHalfLifePointCostRefund(Ov020Node *node, void *context);
void Ov020_QueueRemoveFieldLinksFromSlot(int lo, int hi);
/* Queue the effect unless the slot is unaffected. */
int Ov020_TryAddSlotEffect(
        Ov020Effect *effect, int player, int slot, u16 keyOrSource, u16 kindAndParameter,
        u16 value);

#endif /* GAME_OV020_EFFECTS_H_ */
