#ifndef GAME_OV020_VIEW_H_
#define GAME_OV020_VIEW_H_

#include "ov020_markers.h"
#include "ov020_status.h"
#include "ov020_banner.h"

typedef struct {
    unsigned int w0, w1, w2, w3;
} Ov020Transform;

/* The status panel and the card text take turns using the main display. */
typedef struct {
    int index;
    union { int stepFrame; unsigned int fadeStep; };
    char pad8[0x80];
    Ov020Transform mainBg2, mainBg3, subBg2, subBg3; /* 0x88 */
    int cardText, usedSpiritCard, inputState, inputDelay, music, clock;
} Ov020Scene;

typedef struct Ov020CardText {
    struct Script *script;
    u32 pictureOffset, paletteOffset;
} Ov020CardText;

typedef struct Ov020DuelStatus {
    union {
        Ov020StatusPanel panel;
        struct {
            int enabled, visible, slide, turnPlayer;
            int phase, previousPhase, tick, playerScale, phaseScale;
            int lifePoints[2];
            char pad2C[8];
            int expressions[2];
            int expressionTicks[2], remaining[2], change[2];
            int changeTimer, changeMode;
            char pad5C[4];
            int showBattleValues, promptHidden, resultBanner;
        };
    };
} Ov020DuelStatus;              /* 0x6c */

typedef union {
    u16 raw;
    Ov020BoardLocation location;
} Ov020Selection;

enum {
    ARROW_OFF, ARROW_ATTACKERS, ARROW_SELECTED, ARROW_AIM, ARROW_LAUNCH,
    ARROW_TURN_END = 128, ARROW_MOVE_END = 256
};

typedef struct Ov020BoardView {
    union {
        Ov020BoardMarkers markers;
        struct {
            Ov020BoardEntries entries;
            int previewTicks, missedTouch, tick, opponentWait;
            char pad588[8];
            Ov020Selection cursor, requested, previous; /* 0x590 */
            char pad596[2];
            int pressedAgain;
            char pad59C[0x24];
            int markFade;
            char pad5C4[0x24];
            int linkTimer;
            char pad5EC[0x2c];
            int unusable, attackerMask;
            int arrowState, arrowProgress;
            int attacker, attackerSlot, target, targetSlot;
        };
    };
} Ov020BoardView;

/* The label 0x500 bytes into the board, used for selections and slot relations. */
typedef struct {
    char pad0[0x90];
    Ov020Selection cursor, requested;
    char pad94[0x58];
    u16 relations[2][11];
} Ov020BoardSelection;

enum { ACTION_BUTTONS = 3, NO_ACTION_AREA = 31 };

/* Action menu with the three cached sprite keys and their ages exposed. */
typedef struct Ov020ButtonPanel {
    u16 active;
    Ov020Selection selection;
    int keys[ACTION_BUTTONS];
    u32 ages[ACTION_BUTTONS];
    int actions[ACTION_BUTTONS];
    int opening, current, changed, labelWidth;
    int hover, count, pressed, timer;
} Ov020ButtonPanel;

typedef struct Ov020ActionMenu {
    union {
        Ov020ButtonPanel buttons;
        struct {
            u16 active;
            Ov020Selection selection;
            char pad4[0x18];
            int actions[ACTION_BUTTONS]; /* 0x1c, negative for an empty button */
            int opening, current, changed, labelWidth, hover, count, pressed, timer;
        };
    };
} Ov020ActionMenu;              /* 0x48 */

void Ov020_SetCardTextView(int showText);
void Ov020_UpdateCardText(Ov020CardText *view);

#endif /* GAME_OV020_VIEW_H_ */
