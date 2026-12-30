#include "game/ov022_shared.h"

struct SoundEntry;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_0226679c(void) {
    u16 packet[2];

    packet[0] = 0xe;
    packet[1] = data_ov022_02268e44.unk208;
    Wireless_Send(6, packet, sizeof(packet));
    data_ov022_02268e44.unk20c = 1;
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
