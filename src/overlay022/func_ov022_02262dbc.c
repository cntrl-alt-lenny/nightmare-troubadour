#include "game/ov022_shared.h"

struct SoundEntry;

extern Ov022_02267e44 data_ov022_02267e44;

extern int func_ov022_02262ea8(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02262dbc(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    u16 packet[2];

    scene->unk1f4 = 1;
    if (scene->unk1fc >= 3) {
        scene->unk1fc = func_ov022_02262ea8() + 3;
    }
    packet[0] = 4;
    packet[1] = scene->unk1fc;
    Wireless_Send(3, packet, sizeof(packet));
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
