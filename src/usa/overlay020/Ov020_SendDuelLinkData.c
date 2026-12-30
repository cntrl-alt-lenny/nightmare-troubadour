#include "../game/ov020_duel_link.h"

extern int Wireless_Send(int channel, void *buffer, int size);

int Ov020_SendDuelLinkData(void *packet, int byteCount) {
    return Wireless_Send(5, packet, byteCount);
}
