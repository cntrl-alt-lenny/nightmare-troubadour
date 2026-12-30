typedef struct Script Script;

typedef struct {
    Script *script;
    char pad4[0xc];
    unsigned int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
} Unk021bd310;

extern int Script_GetSharedValue(int index);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern char *GameText_Get(int id);
extern int func_ov004_021bd38c(void *self);
extern int func_ov004_021bd1dc(void *self, char *text, int arg);
extern int func_ov004_021bd310(Unk021bd310 *self);
extern int func_ov004_021bd2c4(Unk021bd310 *self);
extern void func_02005be4(void);
extern void func_02005c1c(int arg);

int func_ov004_021bd4e0(Unk021bd310 *self) {
    int flags = Script_GetSharedValue(0);

    if (Script_GetSharedValue(0) & 1) {
        ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, 0);
    }
    switch (self->unk10) {
    case 0:
        func_ov004_021bd38c(self);
        func_ov004_021bd1dc(self, GameText_Get(0x1b9), 1);
        self->unk10++;
        self->unk14 = 0;
        break;
    case 1:
        func_ov004_021bd310(self);
        if (flags & 1) {
            func_ov004_021bd2c4(self);
            self->unk10++;
            self->unk14 = 0;
        }
        break;
    case 2:
        if (flags & 0x20) {
            self->unk10++;
            self->unk14 = 0;
        }
        break;
    case 3:
        if (self->unk14 >= 15) {
            func_ov004_021bd38c(self);
            if (flags & 8) {
                self->unk10++;
                self->unk14 = 120;
            } else {
                func_ov004_021bd1dc(self, GameText_Get(0x1ba), 0);
                self->unk10++;
                self->unk14 = 0;
            }
        }
        break;
    case 4:
        func_ov004_021bd310(self);
        if (self->unk14 >= 120) {
            if ((flags & 0x100) && (flags & 0x200)) {
                func_ov004_021bd1dc(self, GameText_Get(0x1bf), 0);
            } else if ((flags & 0x100) && (flags & 0x400)) {
                func_ov004_021bd1dc(self, GameText_Get(0x1c0), 0);
            } else if (flags & 2) {
                func_ov004_021bd1dc(self, GameText_Get(0x1bb), 0);
            } else if (flags & 8) {
                func_ov004_021bd1dc(self, GameText_Get(0x1be), 1);
            } else if (flags & 4) {
                func_ov004_021bd1dc(self, GameText_Get(0x1bc), 1);
            } else {
                func_ov004_021bd1dc(self, GameText_Get(0x1bd), 1);
            }
            self->unk10++;
            self->unk14 = 0;
        }
        break;
    case 5:
        func_ov004_021bd310(self);
        if (!(flags & 0x100) && (flags & 2) && self->unk14 >= 105) {
            func_ov004_021bd1dc(self, 0, 1);
            func_ov004_021bd2c4(self);
            func_02005be4();
            func_02005c1c(4);
            self->unk10++;
            self->unk14 = 0;
        }
        break;
    }
    self->unk14++;
    return 1;
}
