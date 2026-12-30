/* game/ov020_selection.h: the state of the duel's current selection or prompt. */
#ifndef GAME_OV020_SELECTION_H_
#define GAME_OV020_SELECTION_H_

#include "types.h"
#include "ov020_effect.h"

/* Proven: the size, and the offset and width of every named member (each is read or written there
 * by matched code). Guessed: the names. A member called flagN or partN is used, but its meaning is
 * not known. Each prompt sets the fields it needs, so not every field is valid all the time. */
/* The alternate names apply during summon choice and placement only. */
typedef struct {
    union {
        struct {
            u32 player : 1;             /* 0x00 */
            u32 : 4;
            u32 active : 1;
            u32 mode : 2;
            u32 card : 15;
            u32 index : 9;
        };
        struct {
            u32 : 5;
            u32 faceUp : 1;
            u32 position : 2;
            u32 : 15;
            u32 : 9;
        };
    };
    u16 unk04;
    u16 unk06;
    u8 unk08;
    u8 unk09;
    u16 unk0a[3];
    u16 unk10[3];
    union {
        struct {
            u16 : 1;
            u16 : 1;
            u16 : 1;
            u16 : 1;
            u16 : 2;
            u16 : 1;
            u16 : 1;
            u16 : 3;
            u16 : 5;
        };
        struct {
            u16 : 1;
            u16 : 1;
            u16 : 1;
            u16 : 1;
            u16 : 2;
            u16 : 1;
            u16 : 1;
            u16 : 3;
            u16 : 5;
        };
    };
    u32 : 8;
    u32 : 8;
    u32 : 8;
    u32 : 8;
} Ov020Selection;               /* 0x1c bytes */

int Ov020_CanPlayHandCardById(int side, int handIndex, int id);
int Ov020_CanPlayHandOrSetCard(Ov020Effect *self, Ov020Effect *other);
int Ov020_CanPlaySetSlotById(int side, int slot, int id);
int Ov020_CanUseFaceUpEffect(Ov020Effect *effect, Ov020Effect *previous);
int func_ov020_021ef208(int side, int slot, u16 id);
void Ov020_ChangeSelectedBattlePosition(int action);
void Ov020_DispatchSelectedAction(void);
int Ov020_FilterControlExchangeMonster(int player, int area, int index);
int Ov020_FilterFengshengMirrorSpirit(int player, int area, int index);
int Ov020_FilterOtherHandCard(int player, int area, int unusedIndex);
int Ov020_FilterOtherHandMonster(int player, int area, int index);
int Ov020_FilterRequestPlayerMonster(int player, int area, int index);
int Ov020_GetOpponentHandAction(int player, int area, int unusedIndex);
int Ov020_GetOpponentHandOrSlotAction(int player, int area, int index);
int Ov020_GetOwnHandAction(int player, int area, int unusedIndex);
int Ov020_GetUnusedDarkScorpionAction(int player, int area, int index);

#endif /* GAME_OV020_SELECTION_H_ */
