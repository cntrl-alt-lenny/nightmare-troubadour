#ifndef GAME_OV020_DUEL_H_
#define GAME_OV020_DUEL_H_

#include "types.h"

#include "ov020_player.h"

/* What the duel remembers about one copy of a card. */
typedef struct {
    u16 count : 2;
    u16 unk2 : 14;
} Ov020CardRecord;

/* A slot or a card copy owns a list of lasting effects. Index zero ends the list.
 * Kinds below 6 use an effect key. Links use the source player and slot instead. */
typedef struct Ov020Node {
    union {
        u16 pair;
        u16 effectId;
        u16 source;
    };
    union {
        struct {
            u16 kind : 4;
            u16 parameter : 4;         /* Countdown for kinds 1 and 2, options on links. */
            u16 : 8;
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
    u32 flags;                      /* 0xf98: bit 0 while a battle is worked out */
    u32 leavingSlots;               /* 0xf9c: bit slot + 16 * player: card is being taken off the field */
    int fieldSpell;                 /* 0xfa0: id of the field spell in force, 0 for none */
    int over;                       /* 0xfa4 */
    Ov020CardRecord unkfa8[OV020_COPY_COUNT];
    Ov020Node nodes[OV020_NODE_COUNT];           /* 0x11a8 */
    int randomSeed;                 /* 0x19a8 */
    int unk19ac;
    int turnPlayer;                 /* 0x19b0 */
    u32 turnCount;                  /* 0x19b4: turns ended so far */
    u32 phase;                      /* 0x19b8 */
    char unk19bc[0x4];
    int winner;                     /* 0x19c0: 1 this player, 2 the other one, 3 nobody */
    char unk19c4[0x4];
    int linked;                     /* 0x19c8: one player is on another console */
    int unk19cc;
    int linkEnded;                  /* 0x19d0 */
    char unk19d4[0x8];
    int turnStep;                   /* 0x19dc: index into the steps of a turn */
    u32 stepState;                  /* 0x19e0: state of the running duel or turn step */
    u32 phaseSubstep;
    u32 scanIndex;                  /* 0x19e8: place in a list that a turn step works through */
    u32 battleStep;                 /* 0x19ec: index into the steps of the battle phase */
    u32 battleStepState;            /* 0x19f0: state of the running battle step */
    char unk19f4[0x10];
    int dialogResult;               /* 0x1a04: what was chosen in the last message box or list */
    int unk1a08;
    int selectedCopy;               /* 0x1a0c: its index * 2 + player */
    int selectionKind;              /* 0x1a10: what may be picked on the field, 0 for no selection */
    int selectionActive;            /* 0x1a14 */
    int selectionDone;              /* 0x1a18: a card was picked */
    int actionRunning;              /* 0x1a1c: selectedAction is being carried out */
    int selectedAction;             /* 0x1a20: 11: picked as a target; 13 + phase: go to that phase */
    int unk1a24;
    int selectionPlayer;            /* 0x1a28: who picks */
    int selectedPlayer;             /* 0x1a2c: whose card was picked */
    u32 selectedArea;               /* 0x1a30: under 11 a slot; 11 hand, 12 extra, 13 deck, 14 grave, 15 removed */
    int selectedIndex;              /* 0x1a34: place in the area; slot = selectedArea + selectedIndex */
    int unk1a38;
    int actionBlockReason;
    char unk1a40[0x10];
    int requestPlayer;              /* 0x1a50: who must answer */
    int unk1a54;
    int requestState;               /* 0x1a58 */
    u16 requestValues[8];           /* 0x1a5c: the question; meaning depends on requestKind */
    u16 replyValues[8];             /* 0x1a6c: the answer; meaning depends on requestKind */
} Ov020Duel;                        /* 0x1a7c bytes */

extern Ov020Duel gOv020_Duel;
extern Ov020Node data_ov020_022821f4[]; /* gOv020_Duel.nodes */
extern Ov020CardRecord data_ov020_02281ff4[]; /* gOv020_Duel.records */

void Ov020_ClearDuelBytes(void *dst, int size);
unsigned int Ov020_CountSetBits(unsigned int bits);
/* Keep the full card ID here to avoid an extra narrowing step in the screen command. */
int Ov020_NextDuelRandom15(void);
unsigned int Ov020_Random(unsigned int upperBound);
int Ov020_ReadPuzzleLine(char *line, int capacity, char **script);
void Ov020_SetDuelFlag(int bit, int set);
void Ov020_SetPlayerFlag(int player, int bit, int enabled);

#endif /* GAME_OV020_DUEL_H_ */
