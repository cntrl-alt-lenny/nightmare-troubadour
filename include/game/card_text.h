#ifndef GAME_CARD_TEXT_H_
#define GAME_CARD_TEXT_H_

#include "game/dialog_text.h"
#include "text.h"

enum { PAGE_IDLE, PAGE_WAIT, PAGE_PREPARE, PAGE_DRAW };
enum { CARD_SHOW_ALL, CARD_NAME_ONLY, CARD_HIDE_DESCRIPTION };

typedef struct CardTextState {
    int visible, id;
    int nameWidth, availableWidth, scroll;   /* pixels */
    int phase, hasMore;
    int attribute, icon;
    int hasCard, mode, redraw;
    TextState description;                  /* 0x30, also addressed as gCardTextTextState */
    int frame;
    int background, foreground;
} CardTextState;                            /* 0x70 bytes */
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
