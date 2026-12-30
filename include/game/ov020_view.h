#ifndef GAME_OV020_VIEW_H_
#define GAME_OV020_VIEW_H_

#include "game/ov020_board.h"
#include "game/types.h"

typedef struct Ov020CardText {
    struct Script *script;
    u32 unk04, unk08;
} Ov020CardText;

typedef struct Ov020DuelStatus {
    struct {
        int enabled, visible, unk08, turnPlayer;
        int phase, unk14, tick, playerScale, unk20;
        int lifePoints[2];
        char unk2c[0x10];
        int unk3c[2], remaining[2], unk4c[2];
        int changeTimer, changeMode;
        char unk5c[4];
        int unk60, unk64, resultBanner;
    };
} Ov020DuelStatus;              /* 0x6c */

typedef union {
    u16 raw;
    Ov020BoardLocation location;
} Ov020Selection;

typedef struct Ov020BoardView {
    struct {
        Ov020BoardEntries entries;
        char unk578[0x70];
        int linkTimer;
        char unk5ec[0x4c];
    };
} Ov020BoardView;

enum { ACTION_BUTTONS = 3, NO_ACTION_AREA = 31 };

/* Action menu with the three cached sprite keys and their ages exposed. */
typedef struct Ov020ButtonPanel {
    u16 active;
    Ov020Selection selection;
    int keys[ACTION_BUTTONS];
    u32 ages[ACTION_BUTTONS];
    int actions[ACTION_BUTTONS];
    int unk28, current, unk30, unk34;
    int unk38, unk3c, pressed, timer;
} Ov020ButtonPanel;

typedef struct Ov020ActionMenu {
    struct {
        u16 active;
        Ov020Selection selection;
        char unk04[0x18];
        int actions[ACTION_BUTTONS]; /* 0x1c, negative for an empty button */
        int unk28, current, unk30, unk34, unk38, unk3c, pressed, timer;
    };
} Ov020ActionMenu;              /* 0x48 */

void Ov020_SetCardTextView(int showText);
void Ov020_UpdateCardText(Ov020CardText *view);

#endif /* GAME_OV020_VIEW_H_ */
