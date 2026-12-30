typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0x2a8];
    char unk2ac[6][0x20];
    int unk36c;
    int unk370;
    char pad374[0xc];
    int unk380;
} UnkStruct;

typedef struct {
    char pad0[0x1b0];
    int unk1b0[6];
} UnkData;

extern UnkData data_ov005_021c087c;
extern char data_ov005_021c07ec[];
extern int Script_GetSharedValue(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov005_021bf3d8(UnkStruct *self) {
    int i;
    int value;

    if (self->unk380 == 0) {
        if (Script_GetSharedValue(0) & 2) {
            for (i = 0; i < 6; i++) {
                sprintf(self->unk2ac[i], data_ov005_021c07ec, i == 0 ? 0 : data_ov005_021c087c.unk1b0[i]);
            }
            self->unk380 = 1;
        }
    } else if (!(Script_GetSharedValue(0) & 2)) {
        self->unk380 = 0;
    }
    for (i = 0; i < self->unk36c; i++) {
        value = 1;
        if (i == self->unk370) {
            value |= 4;
        }
        ScriptObject_SetValue(Script_FindObject(self->script, 3, i + 2), 0, value);
    }
    return 1;
}
