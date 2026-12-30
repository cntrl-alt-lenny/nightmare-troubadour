#include "game/ov005_shared.h"

extern int func_0201efbc(void *);
extern int func_ov005_021beb4c(Ov005_021c0a94 *, int);

int func_ov005_021bf160(Ov005_021c0a94 *self) {
    if (self->script != 0) {
        func_0201efbc(self->script);
        self->script = 0;
    }
    func_ov005_021beb4c(self, 0);
    return 1;
}
