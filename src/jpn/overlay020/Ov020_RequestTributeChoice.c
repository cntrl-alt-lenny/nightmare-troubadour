#include "game/types.h"
#include "../game/ov020_request.h"

/* The low byte is the count. Zero returns a location without paying a tribute. */
void Ov020_RequestTributeChoice(int player, u16 excludedLocation, int options) {
    Ov020_StartPlayerRequest(player, 8, excludedLocation, (u16)options);
}
