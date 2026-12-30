#include "game/ov022_shared.h"

struct SoundEntry;

extern Ov022_02268e44 data_ov022_02268e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_022667f4(int value) {
    u16 packet[2];

    data_ov022_02268e44.unk208 = value;
    packet[0] = 0xd;
    packet[1] = value;
    Wireless_Send(6, packet, sizeof(packet));
    Sound_PlayEffect(0x38, -1, 0, 1);
}
