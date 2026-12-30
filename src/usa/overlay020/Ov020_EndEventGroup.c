#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void Ov020_EndEventGroup(void) {
    u16 request;

    if (gOv020_Chain.suppressEvents != 0) {
        return;
    }
    if (data_ov020_0227fc6c.linked == 0 || data_ov020_0227fc6c.turnPlayer == gOv020_DuelInfo.localPlayer) {
        gOv020_Chain.eventDepth--;
    } else {
        request = 0;
        Ov020_SendLinkMessage(10, -1, &request, sizeof(request));
    }
}
