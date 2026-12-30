/* Exchange duel messages and replies between players. */
#ifndef GAME_OV020_DUEL_LINK_H_
#define GAME_OV020_DUEL_LINK_H_

#include "ov020_effect.h"

#include "ov020_command.h"

/* Also addressed directly at the reply flags, 0x300 bytes into the message. */
typedef struct {
    union {
        u32 unk300;
        struct {
            u32 : 3, unk300_3 : 1, unk300_4 : 1, unk300_5 : 1, unk300_6 : 1;
            u32 unk300_7 : 1, unk300_8 : 1, unk300_9 : 1, unk300_10 : 1, : 3;
            u32 unk300_14 : 1, unk300_15 : 1, unk300_16 : 1, unk300_17 : 1;
            u32 unk300_18 : 1, unk300_19 : 1;
            int balance : 4;
        };
    };
    Ov020Effect effects[2];
    Ov020Command command;
    u8 unk33c, unk33d, unk33e, unk33f;
    u16 unk40, unk42;
} Ov020LinkReply;

extern Ov020LinkReply data_ov020_02280230;

/* The link message and the flags used while the other player replies.
 * Duel setup clears the whole 0x344 bytes up to the chain. */
typedef struct {
    u16 message;
    u16 args[0x17f];
    Ov020LinkReply reply;
} Ov020_0227ff30;

extern Ov020_0227ff30 data_ov020_0227ff30;

void Ov020_AdjustLinkMessageBalance(int message, int sending);
int Ov020_IsRemoteEffect(Ov020Effect *self);
int Ov020_SendDuelLinkData(void *packet, int byteCount);
void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);
void Ov020_SendShortLinkMessage(int message, int first, int second, int third);

#endif /* GAME_OV020_DUEL_LINK_H_ */
