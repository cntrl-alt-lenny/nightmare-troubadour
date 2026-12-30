#include "../game/ov022_shared.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

struct SoundEntry;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_0227d6c0(void) {
    u16 packet[2];

    packet[0] = 0xf;
    packet[1] = 1;
    Wireless_Send(6, packet, sizeof(packet));
    data_ov022_0227fd84.unk214 = 1;
    func_0202d568(0x3a, -1, 0, 1);
}
