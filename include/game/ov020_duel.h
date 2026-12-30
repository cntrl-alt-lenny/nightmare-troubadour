/* Ov020_ResetDuelState clears the whole duel state starting at the first player. */
#ifndef GAME_OV020_DUEL_H_
#define GAME_OV020_DUEL_H_

#include "types.h"
#include "ov020_ai_filter.h"

#include "ov020_card_word.h"
#include "deck_cards.h"

#include "ov020_player.h"

/* What the duel remembers about one copy of a card. */
typedef struct {
    union {
        struct {
            u16 id : 13;
            u16 count : 2;
            u16 known : 1;
        };
        u16 idFlags;
    };
    union { u16 chain; u16 unk2; };
} Ov020CardRecord;

/* A slot or a card copy owns a list of lasting effects. Index zero ends the list.
 * Kinds below 6 use an effect key. Links use the source player and slot instead. */
typedef struct Ov020Node {
    union {
        u16 pair;
        u16 effectId;
        u16 source;
        u16 sourceBits : 16;                 /* player in the low byte, slot in the high byte */
    };
    union {
        struct {
            u16 kind : 4;
            u16 parameter : 4;         /* Countdown for kinds 1 and 2, options on links. */
            u16 unk3 : 8;
        };
        struct {
            u16 : 5;
            u16 remainingTurnPairs : 3;
            u16 : 8;
        };
    };
    u16 value;
    u16 next;
} Ov020Node;                        /* 8 bytes */

#define OV020_NODE_COUNT 256
#define OV020_COPY_COUNT 256

typedef struct {
    Ov020Player players[2];
    u32 flags;                      /* 0x10d0: bit 0 while a battle is worked out */
    u32 leavingSlots;               /* 0x10d4: bit slot + 16 * player: card is being taken off the field */
    u32 removeInstead;              /* 0x10d8: which cards are removed from play instead of going to the grave */
    int fieldSpell;                 /* 0x10dc: id of the field spell in force, 0 for none */
    int over;                       /* 0x10e0 */
    Ov020CardRecord records[OV020_COPY_COUNT];   /* 0x10e4: by index * 2 + player */
    Ov020Node nodes[OV020_NODE_COUNT];           /* 0x14e4 */
    int randomSeed;                 /* 0x1ce4 */
    int serial;                     /* 0x1ce8 */
    int turnPlayer;                 /* 0x1cec */
    u32 turnCount;                  /* 0x1cf0: turns ended so far */
    int timeUpTurn;                 /* 0x1cf4: turnCount when the time ran out, 0xffff before */
    u32 phase;                      /* 0x1cf8 */
    int savedPhase;                 /* 0x1cfc: phase that Last Turn came in */
    int winner;                     /* 0x1d00 */
    int duelKind;                   /* 0x1d04: 3 for a puzzle */
    int lethalCard;                 /* 0x1d08: id of the card that took the last life points */
    int linked;                     /* 0x1d0c: one player is on another console */
    int linkEnded;                  /* 0x1d10 */
    int idle;                       /* 0x1d14: nothing left to wait for before the next step */
    int duelStep;                   /* 0x1d18: index into the steps of a duel */
    int turnStep;                   /* 0x1d1c: index into the steps of a turn */
    u32 stepState;                  /* 0x1d20: state of the running duel or turn step */
    u32 phaseSubstep;
    u32 scanIndex;                  /* 0x1d28: place in a list that a turn step works through */
    u32 battleStep;                 /* 0x1d2c: index into the steps of the battle phase */
    u32 battleStepState;            /* 0x1d30: state of the running battle step */
    int endAfterBattle;             /* 0x1d34: no second main phase */
    int lastTurnState;              /* 0x1d38: state of the handler of Last Turn */
    int recheckField;               /* 0x1d3c: a command ran: look at lasting effects again */
    int recheckCount;               /* 0x1d40: stops rechecks that never end */
    int dialogResult;               /* 0x1d44: what was chosen in the last message box or list */
    int selectionKind;              /* 0x1d48: what may be picked on the field, 0 for no selection */
    int selectionActive;            /* 0x1d4c */
    int selectionDone;              /* 0x1d50: a card was picked */
    int actionRunning;              /* 0x1d54: selectedAction is being carried out */
    int selectionCard;              /* 0x1d58: id of the card that asks for it, or a small number */
    int selectedId;                 /* 0x1d5c: card that was picked */
    int selectedCopy;               /* 0x1d60: its index * 2 + player */
    int selectedAction;             /* 0x1d64: 11: picked as a target; 13 + phase: go to that phase */
    int actionState;                /* 0x1d68 */
    int selectionPlayer;            /* 0x1d6c: who picks */
    int selectedPlayer;             /* 0x1d70: whose card was picked */
    u32 selectedArea;               /* 0x1d74: under 11 a slot; 11 hand, 12 extra, 13 deck, 14 grave, 15 removed */
    int selectedIndex;              /* 0x1d78: place in the area; slot = selectedArea + selectedIndex */
    int actionSlot;                 /* 0x1d7c: slot that the picked card goes to */
    int actionBlockReason;
    int selectionFilter;            /* 0x1d84: function that says whether a card may be picked */
    int commandState;               /* 0x1d88: state of the running command */
    int requestRemote;              /* 0x1d8c: 2: ask the other console, 1: asked, or answering its request */
    int requestActive;              /* 0x1d90 */
    int requestPlayer;              /* 0x1d94: who must answer */
    int requestKind;                /* 0x1d98: 1 to 23 */
    int requestState;               /* 0x1d9c */
    u16 requestValues[8];           /* 0x1da0: the question; meaning depends on requestKind */
    u16 replyValues[8];             /* 0x1db0: the answer; meaning depends on requestKind */
} Ov020Duel;                        /* 0x1dc0 bytes */

/* Keep the full card ID here to avoid an extra narrowing step in the screen command. */
int Ov020_NextDuelRandom15(void);
unsigned int Ov020_Random(unsigned int upperBound);
int Ov020_ReadPuzzleLine(char *line, int capacity, char **script);
void Ov020_SetDuelFlag(int bit, int set);

#endif /* GAME_OV020_DUEL_H_ */
