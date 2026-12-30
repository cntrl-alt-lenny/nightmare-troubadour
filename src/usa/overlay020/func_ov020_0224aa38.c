#include "../game/ov020_chain_state.h"
#include "../game/ov020_event_detail.h"

extern int Ov020_AiCompareBoards(int player);

int func_ov020_0224aa38(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 i;

    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        switch (gOv020_Chain.events[i]) {
        case 6:
        case 7:
        case 8:
            if (effect->player == gOv020_Chain_EventDetails[i].player) {
                return 0;
            }
            break;
        }
    }
    return Ov020_AiCompareBoards(effect->player) < 0;
}
