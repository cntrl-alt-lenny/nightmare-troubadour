#include "game/ov000_object.h"

extern Ov000Object *func_ov000_021bb730(void);

int func_ov000_021bb594(Ov000Object *self) {
    return func_ov000_021bb730() == self;
}
