#include <runtime/string.h>
#include "../game/ov022_shared.h"
#include "../game/shared_scene.h"

extern char data_02093402[];

extern int func_0201a230(int sender, u16 *dst);

int func_ov022_02274bc0(void) {
    u16 packet[256];

    if (func_0201a230(2, packet) == 0) {
        return 0;
    }
    switch (packet[0]) {
    case 0:
        gSharedState.unkb90[0] = packet[1];
        gSharedState.nameLanguages[1] = packet[2];
        strcpy(data_02093402, (char *)&packet[3]);
        data_ov022_0227cb84.unk58 = 1;
        break;
    case 1:
        data_ov022_0227cb84.unk5c = packet[1];
        gSharedState.unkb90[0] = packet[2];
        break;
    }
    return 1;
}
