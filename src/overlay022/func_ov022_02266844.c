#include "game/ov022_shared.h"

struct SoundEntry;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02266844(void) {
    u16 packet;

    data_ov022_02267e44.unk80 = 1;
    data_ov022_02267e44.unk40 = 6;
    packet = 0xb;
    Wireless_Send(6, &packet, sizeof(packet));
    data_ov022_02268e44.unk210 = 0;
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
