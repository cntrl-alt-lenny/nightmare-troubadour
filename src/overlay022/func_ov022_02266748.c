#include "game/ov022_shared.h"

struct SoundEntry;

extern Ov022_02268e44 data_ov022_02268e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02266748(void) {
    u16 packet[2];

    packet[0] = 0xf;
    packet[1] = 1;
    Wireless_Send(6, packet, sizeof(packet));
    data_ov022_02268e44.unk214 = 1;
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
