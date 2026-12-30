#include "../game/ov000_object.h"

extern Ov000Object *func_ov000_021b9584(void);

int func_ov000_021b93e8(Ov000Object *self) {
    return func_ov000_021b9584() == self;
}
