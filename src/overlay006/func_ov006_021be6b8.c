#include "game/ov006_shared.h"

extern int func_0201efbc(void *ptr);
extern int func_ov006_021bd004(void *self);
extern int func_ov006_021bc970(Ov006_021bb7dc *self, int arg1);

int func_ov006_021be6b8(Ov006_021bb7dc *self) {
    if (self->script != 0) {
        func_0201efbc(self->script);
        self->script = 0;
    }
    self->unk50 = 0;
    func_ov006_021bd004(self);
    self->unk50 = 1;
    func_ov006_021bd004(self);
    func_ov006_021bc970(self, 0);
    return 1;
}
