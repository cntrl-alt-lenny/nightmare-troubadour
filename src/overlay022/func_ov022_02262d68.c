#include "game/ov022_shared.h"

struct SoundEntry;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02262d68(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    u16 packet[2];

    scene->unk1f4 = 0;
    packet[0] = 3;
    packet[1] = scene->unk1fc;
    Wireless_Send(3, packet, sizeof(packet));
    Sound_PlayEffect(0x42, -1, 0, 1);
}
