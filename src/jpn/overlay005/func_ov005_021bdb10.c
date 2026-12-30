#include "../game/ov003_shared.h"
#include "../game/ov005_shared.h"
#include "../game/script_player.h"

extern const u32 data_0208c550[];

extern int func_ov005_021bd9ac(Ov005_021c0ef4 *self, int show);
extern int func_ov003_021b5bcc(Ov003_021bb224 *self);
extern int func_ov003_021b58dc(Ov003_021bb224 *self, int value);
extern int func_ov003_021b5a34(Ov003_021bb224 *self);
extern int func_0201ebb0(void);

int func_ov005_021bdb10(Ov005_021c0ef4 *self) {
    Ov003_021bb224 *view = &data_ov003_021b8fa4;
    int value;

    switch (self->unk4) {
    case 0:
        if (self->unk8 == 6) {
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        if (self->script != 0) {
            if ((Script_GetSharedValue(0) & 4) == 0) {
                func_0201edcc(self->script);
                self->script = 0;
                self->unk20 = 0;
                func_ov005_021bd9ac(self, 0);
            } else if (self->unkc == 3) {
                func_ov005_021bd9ac(self, 1);
            }
        } else {
            if ((Script_GetSharedValue(0) & 4) != 0) {
                self->script = func_0201ef40(data_0208c550);
                Script_Start(self->script);
                value = self->unk20;
                self->unk20 = 0;
                func_ov005_021bda28(self, value, 0);
                func_ov005_021bd9ac(self, 0);
            }
            self->unkc = 0;
        }
        if (self->unk14 != 0) {
            if ((Script_GetSharedValue(0) & 8) == 0) {
                func_ov003_021b57fc(view, 0);
                func_ov003_021b5868(view, 0);
                func_ov003_021b5bcc(view);
                self->unk1c = 0;
                self->unk14 = 0;
            } else {
                if (self->unk10 == 10) {
                    func_ov003_021b57fc(view, 1);
                    func_ov003_021b5868(view, 1);
                }
                self->unk18 += 2;
                if (self->unk18 > 0x1f) {
                    self->unk18 = 0x1f;
                }
                func_ov003_021b58dc(view, self->unk18);
                func_ov003_021b58f8(view, self->unk1c);
                func_ov003_021b5a34(view);
            }
        } else {
            if (func_0201ebb0() > 0 && (Script_GetSharedValue(0) & 8) != 0) {
                func_ov003_021b5c10(view, 3);
                func_ov003_021b58dc(view, 0);
                func_ov003_021b57fc(view, 0);
                func_ov003_021b5868(view, 0);
                func_ov003_021b58f8(view, self->unk1c);
                func_ov003_021b5a34(view);
                self->unk14 = 1;
                self->unk18 = 0;
            }
            self->unk10 = 0;
        }
        self->unkc++;
        self->unk10++;
        break;
    case 2:
        return 0;
    }
    self->unk8++;
    return 1;
}
