#include "game/ov022_shared.h"
#include "game/main_shared.h"

struct SoundEntry;

extern Main_020974a8 data_020974a8;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02261508(void) {
    u16 packet[3];

    packet[0] = 1;
    packet[1] = 2;
    packet[2] = data_020974a8.unkf4;
    Wireless_Send(2, packet, sizeof(packet));
    data_ov022_02267e44.unk58 = 0;
    data_ov022_02267e44.unk48--;
    Sound_PlayEffect(0x42, -1, 0, 1);
}
