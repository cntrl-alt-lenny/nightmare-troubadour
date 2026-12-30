#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern void Ov020_QueueAddPlayerEffect(int player, int id, int arg2, int arg3);
extern int Ov020_ResolveNegateAndDestroyEffect(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ResolveCursedSealOfTheForbiddenSpell(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, 5, previous->id);
        return 0x7f;
    case 0x7f:
        Ov020_ResolveNegateAndDestroyEffect(effect, previous);
        break;
    }
    return 0;
}
