#ifndef GAME_OV020_SUMMON_H_
#define GAME_OV020_SUMMON_H_

#include "../game/ov020_card_word.h"
#include "../game/ov020_effect.h"
#include "game/types.h"

enum { CHOOSE_SET, CHOOSE_NORMAL_SUMMON, CHOOSE_SPECIAL_SUMMON };
enum { SUMMON_ATTACK, SUMMON_DEFENCE, ASK_POSITION };

/* The response window and the later notification use separate event numbers. */
enum {
    EVENT_NORMAL_SUMMON = 6, EVENT_FLIP_SUMMON, EVENT_SPECIAL_SUMMON, EVENT_SET_MONSTER,
    RESPOND_NORMAL_SUMMON = 31, RESPOND_FLIP_SUMMON, RESPOND_SPECIAL_SUMMON
};

int func_ov020_021c05a8(int player, int slot);
void func_ov020_0222b08c(int activate, int reply, void *previous);
void func_ov020_0223dd84(int player, int copy, int choice, int options);
void func_ov020_0223ee64(int player, int slot);
void Ov020_StartSelectedFlipSummon(void);
int Ov020_StartSelectedSummon(int normalOrSet, int special, int options);
void func_ov020_0223ed30(
        int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
void Ov020_StartSpecialSummonAskPosition(
        int player, Ov020CardWord *card, int faceUp, int sourceAndFlags);
int Ov020_TryChangePosition(
        Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

#endif /* GAME_OV020_SUMMON_H_ */
