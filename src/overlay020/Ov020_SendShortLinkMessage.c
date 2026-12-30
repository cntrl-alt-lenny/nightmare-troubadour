#include "game/ov020_turn.h"
#include "game/ov020_duel_link.h"

void Ov020_SendShortLinkMessage(int message, int first, int second, int third) {
    unsigned short packet[4];

    packet[0] = message;
    packet[1] = first;
    packet[2] = second;
    packet[3] = third;
    Ov020_SendLinkMessage(message, -1, &packet[1], 6);
}
