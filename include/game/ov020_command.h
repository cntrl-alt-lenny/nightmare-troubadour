/* The local queue and link message 7 carry the same eight bytes. */
#ifndef GAME_OV020_COMMAND_H_
#define GAME_OV020_COMMAND_H_

#include "game/ov020_card_word.h"
#include "game/types.h"
#include "ov020_command_ids.h"

typedef struct {
    u16 : 1;
    u16 : 5;
    u16 : 10;
} Ov020MoveLocation;

typedef struct {
    u16 : 1;
    u16 : 5;
    u16 : 8;
    u16 : 1;
    u16 : 1;
} Ov020CardLocation;

/* P holds the command number and the player in bit 15. A, B and C depend on the handler. */
typedef struct Ov020Command {
    u16 p;
    u16 a;
    u16 b;
    u16 c;
} Ov020Command;

#define DUEL_QUEUE_CAPACITY 256
typedef struct {
    Ov020Command current;
    Ov020Command entries[DUEL_QUEUE_CAPACITY];
    u32 count;                      /* 0x808 */
    int active;                     /* 0x80c: dispatch again while set */
    union {
        int step;
        u32 ticks;
    };
    char unk814[0x4];
    Ov020CardWord card;
} Ov020CommandQueue;              /* 0x81c bytes, cleared together at duel setup */

extern Ov020CommandQueue gOv020_CommandQueue;
#define COMMAND_QUEUE gOv020_CommandQueue
#define COMMAND COMMAND_QUEUE.current
#define COMMAND_PLAYER ((COMMAND.p & DUEL_CMD_PLAYER_BIT) != 0)

void Ov020_AppendStoredCommand(u16 command, u16 a, u16 b, u16 c);
void Ov020_CommandCalculateBattleDamage(void);
void Ov020_CommandCancelBattleDamage(void);
void Ov020_CommandCycleHandHighlight(void);
void Ov020_CommandEndBattleCalculation(void);
void Ov020_CommandEnterBattlePhase(void);
void Ov020_CommandEnterDrawPhase(void);
void Ov020_CommandEnterEndPhase(void);
void Ov020_CommandEnterMainPhaseOne(void);
void Ov020_CommandEnterMainPhaseTwo(void);
void Ov020_CommandEnterStandbyPhase(void);
void Ov020_CommandGainLifePoints(void);
void Ov020_CommandLoseLifePoints(void);
void Ov020_CommandResumeBattleAtStepNine(void);
void Ov020_CommandSetAttackUsed(void);
void Ov020_CommandSetHandOpen(void);
void Ov020_CommandStartBattleCalculation(void);
void Ov020_CommandStartDuel(void);
Ov020Command *Ov020_GetStoredCommandStub(void);
int Ov020_IsAtEndOfStoredCommandsStub(void);
void Ov020_QueueStoredCommands(int allCommands);

#endif /* GAME_OV020_COMMAND_H_ */
