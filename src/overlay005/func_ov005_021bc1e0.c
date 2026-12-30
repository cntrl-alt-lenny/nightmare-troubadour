typedef struct Script Script;
typedef struct ScriptHolder ScriptHolder;
struct SoundEntry;

typedef struct {
    char pad0[0x1c];
    int unk1c;
} Unk021b7a04;

typedef struct {
    char pad0[0x44];
    unsigned short unk44;
    unsigned short unk46;
} Unk02094c60;

typedef struct {
    Script *script;
    char pad4[4];
    int unk8;
    int unkc;
    char pad10[0x1a4];
    int unk1b4[5];
    int unk1c8;
    int unk1cc;
    int unk1d0;
    char pad1d4[0x10];
    int unk1e4;
    int unk1e8;
    char pad1ec[0x10];
    int unk1fc;
    int unk200;
} UnkStruct;

extern Unk02094c60 data_02094c60;
extern ScriptHolder data_ov005_021c0a94;
extern Unk021b7a04 data_ov005_021c0ef4;
extern int Script_GetSharedValue(int index);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov005_021beffc(ScriptHolder *holder, int row);
extern int func_ov005_021bfd48(Unk021b7a04 *self, int value);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov005_021bbd9c(UnkStruct *self, int value);

int func_ov005_021bc1e0(UnkStruct *self) {
    int x;
    int y;
    int i;
    int pressed = data_02094c60.unk44;
    int repeated = data_02094c60.unk46;
    int moved = 0;
    int first = 0;
    int second = 0;
    int row;
    int flags;
    void *object;

    if (Script_GetSharedValue(0) & 8) {
        if (Touch_IsHeld() || func_02006590()) {
            Touch_GetPoint(&x, &y);
            row = (y - 3) / 24 - 1;
            self->unk1e8 = 0;
            if (row >= 0 && row < 5) {
                if (row != self->unk1e4) {
                    self->unk1e4 = row;
                    moved = 1;
                }
            }
            if (x >= 0x50 && x < 0xb0 && y >= 0xa4 && y < 0xb8) {
                first = 1;
                self->unk1e8 = 1;
            }
            if (x >= 0xe0 && x < 0xf8 && y >= 0xa4 && y < 0xbc) {
                self->unk1e8 = 2;
                second = 1;
                if (func_02006590() && self->unk1fc == 0) {
                    self->unk8 = 0;
                    self->unk200 = 1;
                }
            }
        } else if ((pressed & 3) && self->unk1fc == 0) {
            self->unk8 = 0;
            second = 1;
            self->unk200 = 1;
        } else if (repeated & 0xc0) {
            self->unk1e8 = 0;
            if (repeated & 0x40) {
                self->unk1e4--;
                if (self->unk1e4 < 0) {
                    self->unk1e4 = 4;
                }
            } else if (repeated & 0x80) {
                self->unk1e4++;
                if (self->unk1e4 >= 5) {
                    self->unk1e4 = 0;
                }
            }
            moved = 1;
        }
    }
    if (self->unk1fc > 0) {
        self->unk1fc--;
    }
    if (moved) {
        Sound_PlayEffect(0x38, -1, 0, 1);
        func_ov005_021beffc(&data_ov005_021c0a94, self->unk1e4);
        func_ov005_021bfd48(&data_ov005_021c0ef4, self->unk1b4[self->unk1e4]);
    }

    object = Script_FindObject(self->script, 5, 0x17);
    flags = 0x41;
    if (first) {
        flags |= 2;
    }
    ScriptObject_SetValue(object, 12, 0);
    ScriptObject_SetValue(object, 13, 10);
    ScriptObject_SetValue(object, 0, flags);

    object = Script_FindObject(self->script, 5, 0x18);
    flags = 0x41;
    if (second) {
        flags |= 2;
    }
    ScriptObject_SetValue(object, 12, 0);
    ScriptObject_SetValue(object, 13, self->unk1e8 == 2 ? 1 : 0);
    ScriptObject_SetValue(object, 0, flags);

    if (self->unkc == 0xd2) {
        object = Script_FindObject(self->script, 5, 0x10);
        ScriptObject_SetValue(object, 14, -1);
        ScriptObject_SetValue(object, 0, 9);
        for (i = 2; i <= 7; i++) {
            object = Script_FindObject(self->script, 5, i + 15);
            ScriptObject_SetValue(object, 14, -1);
            ScriptObject_SetValue(object, 0, 9);
        }
    }
    if (self->unkc == 0xe4 || self->unkc == 0x26d) {
        Sound_PlayEffect(0x33, -1, 0, 1);
    }
    if (self->unkc == 0xa0 || self->unkc == 0x120 || self->unkc == 0x152 ||
        self->unkc == 0x184 || self->unkc == 0x1b6 || self->unkc == 0x1e8) {
        Sound_PlayEffect(0x35, -1, 0, 1);
    }
    switch (self->unk1d0) {
    case 1:
        if (self->unkc == 0x207) {
            Sound_PlayEffect(0x4e, -1, 0, 1);
        }
        break;
    case 2:
        if (self->unkc == 0x207) {
            Sound_PlayEffect(0x3e, -1, 0, 1);
        }
        break;
    case 3:
        if (self->unkc == 0x1fe) {
            Sound_PlayEffect(0x61, -1, 0, 1);
        }
        break;
    }
    if (self->unk1c8 > self->unk1cc - 0x96) {
        self->unk1c8 -= 5;
        if (self->unk1c8 < 0) {
            self->unk1c8 = 0;
        }
        func_ov005_021bbd9c(self, self->unk1c8);
    }
    return 1;
}
