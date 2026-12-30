#include "../game/ov020_effect.h"
#include "../game/ov020_resolve.h"
#include "../game/ov020_resolve_summon.h"

int Ov020_ResolveSilentMagicianLV4(Ov020Effect *self, Ov020Effect *arg) {
    if (self->event == 0x19) {
        return Ov020_ResolveAddOneSelfCounter(self, arg);
    }
    return Ov020_ResolveSummonNamedListChoice(self, arg);
}
