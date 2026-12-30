#include "../game/ov020_display_commands.h"
#include "../game/ov020_effect.h"

int func_ov020_0221729c(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueShowCardEffect(effect->player, effect->id);
    return 1;
}
