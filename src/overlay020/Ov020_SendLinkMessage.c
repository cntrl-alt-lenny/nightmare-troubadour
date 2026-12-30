#include "game/ov020_turn.h"
#include "game/ov020_duel_link.h"

extern void Ov020_CopyDuelBytes(void *destination, void *source, int size);

/* A header of -1 omits the second halfword. Payload lengths are in bytes. */
void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes) {
    unsigned short packet[128];
    int words = 0;

    packet[words++] = message;
    if (header != -1) {
        packet[words++] = header;
    }
    if (bytes > 0) {
        Ov020_CopyDuelBytes(&packet[words], payload, bytes);
        words += (unsigned)(bytes + 1) >> 1;
    }
    Ov020_AdjustLinkMessageBalance(message, 1);
    Ov020_SendDuelLinkData(packet, words * 2);
}
