#include <runtime/string.h>
#include "game/ov022_shared.h"
#include "game/shared_scene.h"

extern char data_02094d22[];

extern int func_0201a42c(int channel, void *buffer);

int func_ov022_0225fda8(void) {
    u16 packet[256];

    if (func_0201a42c(2, packet) == 0) {
        return 0;
    }
    switch (packet[0]) {
    case 0:
        gSharedState.unkb90[0] = packet[1];
        gSharedState.nameLanguages[1] = packet[2];
        strcpy(data_02094d22, (char *)&packet[3]);
        data_ov022_02267e44.unk58 = 1;
        break;
    case 1:
        data_ov022_02267e44.unk5c = packet[1];
        gSharedState.unkb90[0] = packet[2];
        break;
    }
    return 1;
}
