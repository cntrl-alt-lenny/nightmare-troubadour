/* The local queue and link message 7 carry the same eight bytes. */
#ifndef GAME_OV020_COMMAND_H_
#define GAME_OV020_COMMAND_H_

#include "ov020_command_ids.h"
#include "ov020_field.h"

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 10;                 /* Copy or index, depending on the move. */
} Ov020MoveLocation;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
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
        short delta;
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
        int sourceArea;
        int scratch;
        u32 delay;
    };
    Ov020CardWord card;             /* 0x818: copy being moved, also labelled at 022cf168 */
} Ov020CommandQueue;              /* 0x81c bytes, cleared together at duel setup */

extern Ov020CommandQueue gOv020_CommandQueue;
#define COMMAND_QUEUE gOv020_CommandQueue
#define COMMAND COMMAND_QUEUE.current
#define COMMAND_PLAYER ((COMMAND.p & DUEL_CMD_PLAYER_BIT) != 0)

void Ov020_AppendStoredCommand(u16 command, u16 a, u16 b, u16 c);
void Ov020_CommandCalculateBattleDamage(void);
void Ov020_CommandStartDuel(void);
Ov020Command *Ov020_GetStoredCommandStub(void);
int Ov020_IsAtEndOfStoredCommandsStub(void);
void Ov020_QueueStoredCommands(int allCommands);

#endif /* GAME_OV020_COMMAND_H_ */
