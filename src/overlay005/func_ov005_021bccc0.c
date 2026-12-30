#include "game/ov005_shared.h"

typedef short s16;

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkPos;

extern u32 data_02097b0c[];
extern UnkPos data_ov005_021c0418[];
extern char *data_ov005_021c0468[];
extern char data_ov005_021c05e8[];
extern int sprintf(char *dst, const char *fmt, ...);

int func_ov005_021bccc0(Ov005_021c087c *self) {
    int i;
    int value;
    void *object;

    self->unk1dc = 0;
    self->unk1e0 = 0;
    self->unk1f4 = ~data_02097b0c[self->unkb4[self->unk1ac]] & 0x3ff;
    for (i = 0; i < 10; i++) {
        if (self->unk1f4 & (1 << i)) {
            self->unk1dc = i;
            break;
        }
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 1), 0, 0);
    for (i = 0; i < 5; i++) {
        ScriptObject_SetValue(Script_FindObject(self->script, 5, i), 0, 0);
    }
    for (i = 0; i < 10; i++) {
        value = 0;
        if (self->unk1f4 & (1 << i)) {
            value = 0xb1;
        }
        object = Script_FindObject(self->script, 5, i + 5);
        ScriptObject_SetValue(object, 2, 0);
        ScriptObject_SetValue(object, 3, data_ov005_021c0418[i].unk0 + 0x10);
        ScriptObject_SetValue(object, 4, data_ov005_021c0418[i].unk2 + 0x20);
        ScriptObject_SetValue(object, 15, 1);
        ScriptObject_SetValue(object, 16, i % 5 * 2 + 3);
        ScriptObject_SetValue(object, 14, i);
        ScriptObject_SetValue(object, 0, value);
    }
    sprintf(self->unk14[0], data_ov005_021c05e8, data_ov005_021c0468[self->unkb4[self->unk1ac]]);
    func_ov005_021bbba8((Ov005_021c087c *)self);
    func_ov005_021bba00(self);
    return 1;
}
