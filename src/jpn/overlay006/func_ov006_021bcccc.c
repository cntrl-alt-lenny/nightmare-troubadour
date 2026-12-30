#include "../game/script_player.h"
#include "../game/ov006_shared.h"

extern int func_ov006_021bc864(Ov006_021c03f4 *, int);

int func_ov006_021bcccc(Ov006_021c03f4 *self) {
    if (self->script != 0) {
        func_0201edcc(self->script);
        self->script = 0;
    }
    func_ov006_021bc864(self, 0);
    return 1;
}
