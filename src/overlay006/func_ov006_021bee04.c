typedef struct Script Script;

typedef struct {
    Script *script;
    int unk4;
    int unk8;
    char padC[4];
    int unk10;
    int unk14;
    char pad18[0x3c];
    int unk54;
} UnkStruct;

extern int Script_GetSharedValue(int index);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov006_021becec(UnkStruct *self);
extern int func_ov006_021beb94(UnkStruct *self, int show);
extern int func_ov006_021beaf8(UnkStruct *self);
/* Empty list: defined without parameters, but this caller passes self in r0. */
extern int func_ov006_021bece4(void *self);
extern int func_ov006_021bed94(UnkStruct *self, int arg1);
extern int func_ov006_021be8b4(UnkStruct *self, int arg1);
extern int func_ov006_021bebf8(UnkStruct *self);

int func_ov006_021bee04(UnkStruct *self) {
    int shared = Script_GetSharedValue(0);

    switch (self->unk4) {
    case 0:
        if (self->unk8 == 3) {
            func_ov006_021becec(self);
            func_ov006_021beb94(self, 0);
            func_ov006_021beaf8(self);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        func_ov006_021bece4(self);
        if (self->unk8 == 2) {
            func_ov006_021bed94(self, self->unk54);
        } else if (self->unk8 == 3) {
            func_ov006_021beb94(self, 1);
        }
        if (shared & 2) {
            func_ov006_021beb94(self, 0);
            func_ov006_021be8b4(self, 0);
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 2:
        func_ov006_021bebf8(self);
        if (self->unk8 == 3) {
            func_ov006_021beb94(self, 1);
        }
        if (self->unk8 >= 30) {
            int value = self->unk10 != 0 ? 1 : 0;

            ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, value);
            self->unk14 = 0;
            self->unk4 = 3;
            self->unk8 = 0;
        }
        break;
    case 3:
        func_ov006_021bebf8(self);
        if (!(shared & 2)) {
            ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, 0);
            self->unk4 = 4;
            self->unk8 = 0;
        }
        break;
    case 4:
        func_ov006_021bebf8(self);
        if (self->unk8 >= 30) {
            func_ov006_021beb94(self, 0);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 5:
        return 0;
    }
    self->unk8++;
    return 1;
}
