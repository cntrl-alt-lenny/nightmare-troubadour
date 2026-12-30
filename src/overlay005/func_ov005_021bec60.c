typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[4];
    int unk8;
    char unkc[5][0x20];
    char padac[4];
    int unkb0;
    int unkb4;
} Unk021be974;

extern int data_ov005_021c0a30[];
extern const char data_ov005_021c07d8[];
extern void *Script_FindObject(Script *script, int type, int index);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_020274c8(int arg0);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov005_021be974(Unk021be974 *arg0);
extern int func_ov005_021be5d8(Unk021be974 *arg0);

int func_ov005_021bec60(Unk021be974 *self) {
    void *object;
    int rest;
    int index;

    if (self->unk8 >= 0x120) {
        index = (self->unk8 - 0x120) / 50;
        rest = (self->unk8 - 0x120) % 50;
        if (index >= 0 && index < 5 && rest == 0) {
            object = Script_FindObject(self->script, 5, index + 2);
            ScriptObject_SetValue(object, 0, ScriptObject_GetValueThunk(object, 0) | 1);
            self->unkb0 = index;
            self->unkb4 = data_ov005_021c0a30[self->unkb0];
            if (func_020274c8(self->unkb4) == 0) {
                object = Script_FindObject(self->script, 5, index + 7);
                ScriptObject_SetValue(object, 0, ScriptObject_GetValueThunk(object, 0) | 1);
            }
            sprintf(self->unkc[index], data_ov005_021c07d8, self->unkb4);
            func_ov005_021be974(self);
            func_ov005_021be5d8(self);
        }
    }
    return 1;
}
