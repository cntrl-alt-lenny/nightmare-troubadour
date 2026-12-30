#include "game/ov006_shared.h"

extern int func_0201efbc(void *);
extern int func_ov006_021beb94(Ov006_021c03f4 *, int);

int func_ov006_021beffc(Ov006_021c03f4 *self) {
    if (self->script != 0) {
        func_0201efbc(self->script);
        self->script = 0;
    }
    func_ov006_021beb94(self, 0);
    return 1;
}
