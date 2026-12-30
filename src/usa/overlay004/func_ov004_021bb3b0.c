#include "../game/ov004_shared.h"
#include "../game/script_player.h"

extern char *GameText_Get(int id);
extern int func_ov004_021bb25c(void *self);
extern int func_ov004_021bb0f0(Ov004_021bd310 *self, char *text, int arg);
extern int func_ov004_021bb1e0(Ov004_021bd310 *self);
extern int func_ov004_021bb194(void *self);
extern void func_02005b0c(void);
extern void func_02005b44(int arg);

int func_ov004_021bb3b0(Ov004_021bd310 *self) {
    int flags = Script_GetSharedValue(0);

    if (Script_GetSharedValue(0) & 1) {
        ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, 0);
    }
    switch (self->unk10) {
    case 0:
        func_ov004_021bb25c(self);
        func_ov004_021bb0f0(self, GameText_Get(0x1b9), 1);
        self->unk10++;
        self->unk14 = 0;
        break;
    case 1:
        func_ov004_021bb1e0(self);
        if (flags & 1) {
            func_ov004_021bb194(self);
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
            func_ov004_021bb25c(self);
            if (flags & 8) {
                self->unk10++;
                self->unk14 = 120;
            } else {
                func_ov004_021bb0f0(self, GameText_Get(0x1ba), 0);
                self->unk10++;
                self->unk14 = 0;
            }
        }
        break;
    case 4:
        func_ov004_021bb1e0(self);
        if (self->unk14 >= 120) {
            if ((flags & 0x100) && (flags & 0x200)) {
                func_ov004_021bb0f0(self, GameText_Get(0x1bf), 0);
            } else if ((flags & 0x100) && (flags & 0x400)) {
                func_ov004_021bb0f0(self, GameText_Get(0x1c0), 0);
            } else if (flags & 2) {
                func_ov004_021bb0f0(self, GameText_Get(0x1bb), 0);
            } else if (flags & 8) {
                func_ov004_021bb0f0(self, GameText_Get(0x1be), 1);
            } else if (flags & 4) {
                func_ov004_021bb0f0(self, GameText_Get(0x1bc), 1);
            } else {
                func_ov004_021bb0f0(self, GameText_Get(0x1bd), 1);
            }
            self->unk10++;
            self->unk14 = 0;
        }
        break;
    case 5:
        func_ov004_021bb1e0(self);
        if (!(flags & 0x100) && (flags & 2) && self->unk14 >= 105) {
            func_ov004_021bb0f0(self, 0, 1);
            func_ov004_021bb194(self);
            func_02005b0c();
            func_02005b44(4);
            self->unk10++;
            self->unk14 = 0;
        }
        break;
    }
    self->unk14++;
    return 1;
}
