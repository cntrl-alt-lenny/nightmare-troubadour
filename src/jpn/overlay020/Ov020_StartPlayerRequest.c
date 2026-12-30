#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_ActivatePlayerRequest(void);

void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second) {
    data_ov020_0227f9cc.requestPlayer = player;
    data_ov020_0227f9cc.requestKind = kind;
    data_ov020_022803cc.requestValues[0] = first;
    data_ov020_022803cc.requestValues[1] = second;
    Ov020_ActivatePlayerRequest();
}
