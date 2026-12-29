#ifndef GAME_OV020_TURN_H_
#define GAME_OV020_TURN_H_

#include "ov020_field.h"
#include "ov020_command.h"
#include "ov020_duel_info.h"
#include "ov020_turn_view.h"
#include "ov020_command_ids.h"

/* The label the original uses for a request's values and the reply to them. They are
 * TURN.requestValues and TURN.replyValues, reached from a base inside the same state. */
typedef struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} Ov020RequestAndReply;

#include "ov020_player_types.h"
#define DUEL_INFO gOv020_DuelInfo
#define PLAYER_TYPE gOv020_PlayerTypes

enum { COMPUTER_PLAYER = 1, REMOTE_PLAYER = 2 };
enum { PUZZLE_DUEL = 3, PHASE_ACTION_BASE = 13 };
enum { WIN_LOCAL = 1, WIN_OTHER = 2, WIN_DRAW = 3 };
enum { EVENT_DRAW = 1, EVENT_STANDBY, EVENT_TO_BATTLE, EVENT_TO_END, EVENT_END_PHASE };

/* Message numbers are independent of duel commands. Message 7 carries a command. */
enum {
    LINK_END = 1,
    LINK_RESULT,
    LINK_RESULT_ACK,
    LINK_COMMAND = 7,
    LINK_COMMAND_ACK,
    LINK_EVENT,
    LINK_EVENT_GROUP,
    LINK_EVENTS,
    LINK_ASK_EVENT_REPLY,
    LINK_PASS_EVENT,
    LINK_EVENT_REPLY,
    LINK_ASK_CHAIN_REPLY,
    LINK_PASS_CHAIN,
    LINK_CHAIN_REPLY,
    LINK_CHAIN_ENTRY,
    LINK_CURRENT_INDEX,
    LINK_QUEUE_EFFECT,
    LINK_BEGIN_PLACEMENT,
    LINK_SELECTION,
    LINK_PLACEMENT_ACK,
    LINK_RESOLVE,
    LINK_RESOLVED,
    LINK_CHOOSE,
    LINK_CHOSEN,
    LINK_START,
    LINK_STARTED,
    LINK_REQUEST,
    LINK_ANSWER
};

typedef struct {
    u16 message;
    u16 args[383];
    union {
        u32 flags;
        struct {
            u32 resultReady : 1;
            u32 placementDone : 1;
            u32 commandReceived : 1;
            u32 commandReady : 1;
            u32 : 1;
            u32 replyReady : 1;
            u32 : 3;
            u32 answerReady : 1;
            u32 : 1;
            u32 choiceDone : 1;
            u32 : 1;
            u32 startDone : 1;
            u32 : 1;
            signed int balance : 4;
            u32 : 13;
        };
    };
    char pad304[12];
} Ov020LinkBuffer;

/* Link requests reset one byte at a time. The handlers also address each
 * halfword through its own label. */
typedef struct {
    u16 commandStep : 8;
    u16 start : 8;
} Ov020LinkStart;
typedef struct {
    u16 choose : 8;
    u16 resolve : 8;
} Ov020LinkChoiceResolve;

enum {
    LINK_PLACEMENT_DONE = 2,
    LINK_COMMAND_DONE = 8,
    LINK_REPLY_REQUESTED = 0x10,
    LINK_REPLY_READY = 0x20,
    LINK_ANSWER_READY = 0x200,
    LINK_CHOICE_REQUESTED = 0x400,
    LINK_CHOICE_DONE = 0x800,
    LINK_START_REQUESTED = 0x1000,
    LINK_START_DONE = 0x2000,
    LINK_RESOLUTION_REQUESTED = 0x4000
};

#endif /* GAME_OV020_TURN_H_ */
