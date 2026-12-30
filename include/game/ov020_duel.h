#ifndef GAME_OV020_DUEL_H_
#define GAME_OV020_DUEL_H_

#include "types.h"

#include "ov020_player.h"

/* A slot or a card copy owns a list of lasting effects. Index zero ends the list.
 * Kinds below 6 use an effect key. Links use the source player and slot instead. */
typedef struct Ov020Node {
    union {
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

typedef struct {
    Ov020Player players[2];
    u32 flags;                      /* 0xf98: bit 0 while a battle is worked out */
    char unkf9c[0x20c];
    Ov020Node nodes[OV020_NODE_COUNT];           /* 0x11a8 */
    int randomSeed;                 /* 0x19a8 */
    int unk19ac;
    int turnPlayer;                 /* 0x19b0 */
    u32 turnCount;                  /* 0x19b4: turns ended so far */
    u32 phase;                      /* 0x19b8 */
    char unk19bc[0x20];
    int turnStep;                   /* 0x19dc: index into the steps of a turn */
    u32 stepState;                  /* 0x19e0: state of the running duel or turn step */
    char unk19e4[0x8];
    u32 battleStep;                 /* 0x19ec: index into the steps of the battle phase */
    u32 battleStepState;            /* 0x19f0: state of the running battle step */
    int unk19f4;
    int lastTurnState;              /* 0x19f8: state of the handler of Last Turn */
    char unk19fc[0x8];
    int dialogResult;               /* 0x1a04: what was chosen in the last message box or list */
    char unk1a08[0x8];
    int selectionKind;              /* 0x1a10: what may be picked on the field, 0 for no selection */
    int selectionActive;            /* 0x1a14 */
    int selectionDone;              /* 0x1a18: a card was picked */
    int unk1a1c;
    int selectedAction;             /* 0x1a20: 11: picked as a target; 13 + phase: go to that phase */
    int unk1a24;
    int selectionPlayer;            /* 0x1a28: who picks */
    char unk1a2c[0x8];
    int selectedIndex;              /* 0x1a34: place in the area; slot = selectedArea + selectedIndex */
    int unk1a38;
    int actionBlockReason;
    char unk1a40[0x10];
    int requestPlayer;              /* 0x1a50: who must answer */
    int requestKind;                /* 0x1a54: 1 to 23 */
    int requestState;               /* 0x1a58 */
    u16 requestValues[8];           /* 0x1a5c: the question; meaning depends on requestKind */
    u16 replyValues[8];             /* 0x1a6c: the answer; meaning depends on requestKind */
} Ov020Duel;                        /* 0x1a7c bytes */

extern Ov020Duel gOv020_Duel;

void Ov020_ClearDuelBytes(void *dst, int size);
unsigned int Ov020_CountSetBits(unsigned int bits);
/* Keep the full card ID here to avoid an extra narrowing step in the screen command. */
int Ov020_NextDuelRandom15(void);
unsigned int Ov020_Random(unsigned int upperBound);
int Ov020_ReadPuzzleLine(char *line, int capacity, char **script);
void Ov020_SetDuelFlag(int bit, int set);
void Ov020_SetPlayerFlag(int player, int bit, int enabled);

#endif /* GAME_OV020_DUEL_H_ */
