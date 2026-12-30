#include "../game/ov020_request_values.h"
#include "../game/ov020_field.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_request.h"

/* targets[0] holds the die roll. */
int Ov020_ResolveBlindDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov020_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        effect->targets[0] = data_ov020_0228066c.replyValues[0];
        Ov020_DestroySlots(effect, Ov020_GetFittingSlots(effect));
        return 0;
    default:
        return 0;
    }
}
