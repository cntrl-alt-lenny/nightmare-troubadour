#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void Ov020_BeginEventGroup(void) {
    u16 request;

    if (gOv020_Chain.suppressEvents != 0) {
        return;
    }
    if (data_ov020_0227f9cc.linked == 0 || data_ov020_0227f9cc.turnPlayer == gOv020_DuelInfo.localPlayer) {
        if (gOv020_Chain.eventDepth++ != 0) {
            return;
        }
        gOv020_Chain.eventCount = 0;
        gOv020_Chain.awaitingReply = 0;
        gOv020_Chain.eventGroup++;
    } else {
        request = 1;
        Ov020_SendLinkMessage(10, -1, &request, sizeof(request));
    }
}
