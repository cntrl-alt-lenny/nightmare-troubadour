#include "game/ov022_shared.h"

struct SoundEntry;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_022668a4(void) {
    u16 packet;

    data_ov022_02267e44.unk40 = 1;
    data_ov022_02267e44.unk48 = 4;
    packet = 0xa;
    Wireless_Send(6, &packet, sizeof(packet));
    Sound_PlayEffect(0x42, -1, 0, 1);
}
