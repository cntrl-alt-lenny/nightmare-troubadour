#ifndef GAME_OV020_VIEW_H_
#define GAME_OV020_VIEW_H_

#include "game/ov020_board.h"
#include "game/types.h"

typedef struct Ov020CardText {
    struct Script *script;
    u32 unk04, unk08;
} Ov020CardText;

typedef union {
    u16 unk00;
    Ov020BoardLocation unk00_b;
} Ov020Selection;

enum { ACTION_BUTTONS = 3, NO_ACTION_AREA = 31 };

/* Action menu with the three cached sprite keys and their ages exposed. */
typedef struct Ov020ButtonPanel {
    char unk00[0x1c];
    int actions[ACTION_BUTTONS];
    char unk28[0x20];
} Ov020ButtonPanel;

typedef struct Ov020ActionMenu {
    struct {
        char unk00[0x1c];
        int actions[ACTION_BUTTONS]; /* 0x1c, negative for an empty button */
        int unk28, unk2c, unk30, unk34, unk38, unk3c, unk40, unk44;
    };
} Ov020ActionMenu;              /* 0x48 */

void Ov020_SetCardTextView(int showText);
void Ov020_UpdateCardText(Ov020CardText *view);

#endif /* GAME_OV020_VIEW_H_ */
