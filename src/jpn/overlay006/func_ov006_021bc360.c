#include "../game/script_player.h"
#include "../game/ov006_shared.h"

extern int func_ov006_021bacd4(void *self);
extern int func_ov006_021ba640(Ov006_021bb7dc *self, int arg1);

int func_ov006_021bc360(Ov006_021bb7dc *self) {
    if (self->script != 0) {
        func_0201edcc(self->script);
        self->script = 0;
    }
    self->unk50 = 0;
    func_ov006_021bacd4(self);
    self->unk50 = 1;
    func_ov006_021bacd4(self);
    func_ov006_021ba640(self, 0);
    return 1;
}
