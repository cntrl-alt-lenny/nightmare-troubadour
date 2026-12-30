#include "../game/ov020_request_values.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_request.h"

extern void Ov020_CopyDuelBytes(void *destination, const void *source, unsigned int size);

void Ov020_StartPlayerRequestWithValues(int player, int kind, void *values, int count) {
    TURN.requestPlayer = player;
    TURN.requestKind = kind;
    if (count > 8) {
        count = 8;
    }
    Ov020_CopyDuelBytes(gOv020_RequestValues, values, count * sizeof(u16));
    Ov020_ActivatePlayerRequest();
}
