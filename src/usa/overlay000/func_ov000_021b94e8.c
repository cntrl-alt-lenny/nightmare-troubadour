#include "../game/ov000_object.h"

extern Ov000Object *func_ov000_021b9684(void);

int func_ov000_021b94e8(Ov000Object *self) {
    return func_ov000_021b9684() == self;
}
