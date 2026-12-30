#include "game/ov005_shared.h"
#include "game/script_player.h"

int func_ov005_021bc688(Ov005_021c087c *self) {
    int i;
    int value;

    self->unk1e4 = 0;
    self->unk1e8 = 0;
    for (i = 0; i < 10; i++) {
        value = 0;
        if (self->unk1f4 & (1 << i)) {
            value = 9;
        }
        ScriptObject_SetValue(Script_FindObject(self->script, 5, i + 5), 0, value);
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 15), 0, 0);
    func_ov005_021bfd48(&data_ov005_021c0ef4, self->unk1b4[self->unk1e4]);
    func_ov005_021bbed0(self, 0);
    return 1;
}
