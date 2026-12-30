#include "../game/ov020_effect.h"
#include "../game/ov020_resolve.h"
#include "../game/ov020_resolve_moves.h"

int Ov020_ResolveDragonsGunfire(Ov020Effect *self, Ov020Effect *arg) {
    switch (self->targets[2]) {
    case 1:
        return Ov020_ResolveLifePointChanges(self, arg);
    case 2:
        return Ov020_ResolveDestroyTarget(self, arg);
    }
    return 0;
}
