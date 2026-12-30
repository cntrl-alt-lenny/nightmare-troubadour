/* The local queue and link message 7 carry the same eight bytes. */
#ifndef GAME_OV020_COMMAND_H_
#define GAME_OV020_COMMAND_H_

#include "../game/ov020_card_word.h"
#include "game/types.h"
#include "game/ov020_command_ids.h"

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;                  /* Copy or index, depending on the move. */
    u16 : 2;
} Ov020MoveLocation;

typedef union {
    u16 raw;
    struct {
        u16 player : 1;
        u16 area : 5;
        u16 index : 8;
        u16 faceUp : 1;
        u16 battlePosition : 1;
    };
} Ov020CardLocation;

/* P holds the command number and the player in bit 15. A, B and C depend on the handler. */
typedef struct Ov020Command {
    u16 p;
    union {
        u16 a;
        Ov020MoveLocation source;
        Ov020CardLocation placement;
    };
    union {
        u16 b;
        Ov020MoveLocation destination;
        Ov020CardLocation handPlacement;
    };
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
    union {
        int remaining;
        u32 delay;
    };
    Ov020CardWord card;
} Ov020CommandQueue;              /* 0x81c bytes, cleared together at duel setup */

extern Ov020CommandQueue gOv020_CommandQueue;
#define COMMAND_QUEUE gOv020_CommandQueue
#define COMMAND COMMAND_QUEUE.current
#define COMMAND_PLAYER ((COMMAND.p & DUEL_CMD_PLAYER_BIT) != 0)

void Ov020_AppendStoredCommand(u16 command, u16 a, u16 b, u16 c);
void Ov020_CommandAddSlotEffect(void);
void Ov020_CommandAttackDirectly(void);
void Ov020_CommandAttackMonster(void);
void Ov020_CommandCalculateBattleDamage(void);
void Ov020_CommandCancelBattleDamage(void);
void Ov020_CommandCardActivation(void);
void Ov020_CommandChangeCounters(void);
void Ov020_CommandChangePosition(void);
void Ov020_CommandChangeTurn(void);
void Ov020_CommandClearPendingActivation(void);
void Ov020_CommandClearTurnFlags(void);
void Ov020_CommandCycleHandHighlight(void);
void Ov020_CommandEndBattleCalculation(void);
void Ov020_CommandEndBattlePhase(void);
void Ov020_CommandEnterBattlePhase(void);
void Ov020_CommandEnterDrawPhase(void);
void Ov020_CommandEnterEndPhase(void);
void Ov020_CommandEnterMainPhaseOne(void);
void Ov020_CommandEnterMainPhaseTwo(void);
void Ov020_CommandEnterStandbyPhase(void);
void Ov020_CommandFlipCard(void);
void Ov020_CommandGainLifePoints(void);
void Ov020_CommandLinkSlots(void);
void Ov020_CommandLoseDuel(void);
void Ov020_CommandLoseLifePoints(void);
void Ov020_CommandNegateAttack(void);
void Ov020_CommandRecordFusionMaterial(void);
void Ov020_CommandRemoveSlotEffect(void);
void Ov020_CommandResetAttacks(void);
void Ov020_CommandResumeBattleAtStepNine(void);
void Ov020_CommandSaveBattleSlot(void);
void Ov020_CommandSetAttackUsed(void);
void Ov020_CommandSetDuelFlag(void);
void Ov020_CommandSetFieldSpell(void);
void Ov020_CommandSetHandOpen(void);
void Ov020_CommandSetLifePoints(void);
void Ov020_CommandSetPlayerFlag(void);
void Ov020_CommandSetSlotCounter(void);
void Ov020_CommandSetSlotFlag(void);
void Ov020_CommandSetSteelScorpionCount(void);
void Ov020_CommandSetUpCard(void);
void Ov020_CommandStartBattleCalculation(void);
void Ov020_CommandStartDuel(void);
void Ov020_CommandUpdateCounter(void);
void Ov020_CommandUpdateEffectNode(void);
Ov020Command *Ov020_GetStoredCommandStub(void);
int Ov020_IsAtEndOfStoredCommandsStub(void);
void Ov020_QueueStoredCommands(int allCommands);

#endif /* GAME_OV020_COMMAND_H_ */
