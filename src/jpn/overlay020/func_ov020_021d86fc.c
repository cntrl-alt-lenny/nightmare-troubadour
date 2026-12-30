#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void func_ov020_021d86fc(void) {
    u16 request;

    if (gOv020_Chain.suppressEvents != 0) {
        return;
    }
    if (data_ov020_0227f9cc.linked == 0 || data_ov020_0227f9cc.turnPlayer == gOv020_DuelInfo.localPlayer) {
        if (gOv020_Chain.eventDepth++ == 0) {
            gOv020_Chain.eventGroup++;
        }
    } else {
        request = 2;
        Ov020_SendLinkMessage(10, -1, &request, sizeof(request));
    }
}
