#include "../game/ov022_shared.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

struct SoundEntry;

extern void func_ov022_02279668(int index);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02279008(void) {
    u16 packet;

    func_ov022_02279668(data_ov022_0227db84.unk18c);
    packet = 5;
    Wireless_Send(3, &packet, sizeof(packet));
    func_0202d528(0x3a, -1, 0, 1);
    data_ov022_0227cb84.unk48++;
}
