#ifndef GAME_CARD_TEXT_H_
#define GAME_CARD_TEXT_H_

#include "../game/scene2d.h"
#include "game/types.h"

typedef struct CardTextState {
    int visible, unk04;
    int nameWidth, unk0c, scroll;   /* pixels */
    int phase, unk18;
    int unk1c, icon;
    TextState description;          /* 0x24, also addressed as data_021a9e00 */
    int unk58, unk5c, unk60;
} CardTextState;                            /* 0x64 bytes */
extern CardTextState gCardText;

extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern int Layer_IsSubBackground(int layer);
extern int Layer_GetBackgroundPlaneBit(int layer);
extern int Card_IsMonster(int id);

extern CardTextState *CardText_GetState(void);
extern int CardText_IsEnabled(void);
extern int CardText_Update(void);
extern char *Card_GetAttributeName(int attribute);
extern char *Card_GetIconName(int icon);
extern char *Card_GetKindName(int kind);
extern char *Card_GetTypeName(int type);
extern char *GameText_GetCardAttribute(int id);
extern char *GameText_GetCardType(int id);

#endif /* GAME_CARD_TEXT_H_ */
