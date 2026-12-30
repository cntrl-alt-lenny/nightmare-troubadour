#include "../game/ov020_request_values.h"
#include "../game/ov020_field.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_request.h"

int Ov020_ResolveNeedleWall(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov020_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f: {
        u32 roll = data_ov020_0228066c.replyValues[0];
        if (roll == 6) {
            return 0x80;
        }
        Ov020_DestroySlot(effect, 1 - effect->player, roll - 1);
        return 0;
    }
    }
    return 0;
}
