#include "game/ov020_request_values.h"
#include "game/ov020_field.h"
#include "game/ov020_chain.h"
#include "game/ov020_field_counts.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_request.h"
#include "game/ov020_target_monster.h"

int Ov020_ResolvePineappleBlast(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count = Ov020_CountMonsters(1 - effect->player);
    if (count <= Ov020_CountMonsters(effect->player)) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case 0x80:
        return 0x7f;
    case 0x7f:
        if (Ov020_CountSlotsWhere(effect,
                Ov020_FitsSlotDestroyOpposingMonsters) == 0) {
            return 0;
        }
        Ov020_RequestChooseEffectTarget(1 - effect->player, effect->id, 0);
        return 0x7e;
    case 0x7e: {
        int target = data_ov020_02282a4c.replyValues[0];
        Ov020_DestroySlot(effect, target & 0xff, (target >> 8) & 0xff);
        return 0x7f;
    }
    default:
        return 0;
    }
}
