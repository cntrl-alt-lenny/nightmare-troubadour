#include "../game/ov022_shared.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

struct SoundEntry;

extern int func_ov022_02279e74(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02279d88(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    u16 packet[2];

    scene->unk1f4 = 1;
    if (scene->unk1fc >= 3) {
        scene->unk1fc = func_ov022_02279e74() + 3;
    }
    packet[0] = 4;
    packet[1] = scene->unk1fc;
    Wireless_Send(3, packet, sizeof(packet));
    func_0202d568(0x3a, -1, 0, 1);
}
