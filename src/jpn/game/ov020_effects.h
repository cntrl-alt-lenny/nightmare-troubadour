/* A lasting effect belongs to a field slot, a saved battle slot or a card copy. */
#ifndef GAME_OV020_EFFECTS_H_
#define GAME_OV020_EFFECTS_H_

#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player.h"
#include "game/types.h"

enum { FIRST_LINK_KIND = 6, FIRST_ATTACHMENT_KIND = 10, CAPTURE_LINK = 13 };
#define NO_LINK 0xffff

int Ov020_FindFreeEffectNode(int unused);
void Ov020_DeleteEffectNode(int index);

int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);

void func_ov020_021bb57c(int player, int slot, int kindAndParameter, int pair, int value);
int Ov020_ClearSlotEffectChain(Ov020Slot *slot);
Ov020Node *Ov020_FindNodeWhereFromSlot(
        Ov020Slot *slot, int (*test)(Ov020Node *, void *), void *context);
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
