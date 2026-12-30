typedef unsigned int u32;

typedef struct Script Script;
typedef struct SoundEntry SoundEntry;

typedef struct {
    Script *script;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    char pad1C[0x24];
    int unk40[10];
    int unk68[10];
    char pad90[0xc0];
    int unk150[2];
    int unk158;
    int unk15C;
    int unk160;
} UnkStruct;

extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern int func_ov007_021b6d98(UnkStruct *self);
extern int func_ov007_021b7860(UnkStruct *self);
extern int func_ov007_021b6e48(UnkStruct *self);

int func_ov007_021b7204(UnkStruct *self) {
    void *object;
    int i;
    int flags;

    if (self->unkC == 0xf) {
        Sound_PlayEffect(0x35, -1, 0, 1);
    } else if (self->unkC == 0x1e) {
        int tile = self->unk10 + self->unk14 * 5;

        self->unk68[tile] = 1;
        self->unk150[self->unk158] = tile;
        self->unk158++;
        if (self->unk158 < 2) {
            ScriptObject_SetValue(Script_FindObject(self->script, 3, 2), 0xb, 0x1f);
            self->unk8 = 1;
        } else {
            self->unk160 = self->unk40[self->unk150[0]] == self->unk40[self->unk150[1]];
        }
    } else if (self->unkC == 0x2d && self->unk160 != 0) {
        for (i = 0; i < 2; i++) {
            object = Script_FindObject(self->script, 3, i + 3);
            ScriptObject_SetValue(object, 3, (self->unk150[i] % 5 - 2) * 0x48);
            ScriptObject_SetValue(object, 4, self->unk150[i] / 5 == 0 ? 0x38 : -0x38);
            ScriptObject_SetValue(object, 5, 2);
            ScriptObject_SetValue(object, 0, 1);
        }
        self->unk18++;
        self->unk15C++;
        Sound_PlayEffect(0x4e, -1, 0, 1);
        func_ov007_021b6d98(self);
    } else if (self->unkC == 0x3c && self->unk160 == 0) {
        for (i = 0; i < 2; i++) {
            object = Script_FindObject(self->script, 3, self->unk150[i] + 5);
            ScriptObject_SetValue(object, 0, (ScriptObject_GetValueThunk(object, 0) & ~2) | 0x80);
        }
    } else if (self->unkC == 0x5a) {
        if (self->unk15C >= 5) {
            for (i = 0; i < 10; i++) {
                object = Script_FindObject(self->script, 3, i + 5);
                flags = ScriptObject_GetValueThunk(object, 0) | 8;
                ScriptObject_SetValue(object, 0, flags);
            }
        } else {
            if (self->unk40[self->unk150[0]] != self->unk40[self->unk150[1]]) {
                self->unk68[self->unk150[0]] = 0;
                self->unk68[self->unk150[1]] = 0;
            }
            ScriptObject_SetValue(Script_FindObject(self->script, 3, 2), 0xb, 0x1f);
            self->unk158 = 0;
            self->unk8 = 1;
        }
    } else if (self->unkC == 0xa5) {
        func_ov007_021b7860(self);
        self->unk8 = 1;
    }
    func_ov007_021b6e48(self);
    return 1;
}
