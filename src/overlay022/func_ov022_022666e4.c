#include "game/ov022_shared.h"

struct SoundEntry;

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern void func_ov022_022668fc(int isDone);

void func_ov022_022666e4(void) {
    u16 packet[2];

    packet[0] = 0xf;
    packet[1] = 0;
    Wireless_Send(6, packet, sizeof(packet));
    if (data_ov022_02267e44.unk48 == 0xd) {
        func_ov022_022668fc(0);
    }
    Sound_PlayEffect(0x42, -1, 0, 1);
}
