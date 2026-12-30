#include "../game/ov010_shared.h"
#include "../game/script_player.h"
#include "../game/ov003_shared.h"

extern const u32 data_0208e1d0[];

extern int func_0201ebf8(void);
extern int func_ov010_021bcfe8(Ov010_021bf204 *self, int show);
extern int func_ov010_021bd118(Ov010_021bf204 *self, int value);
extern int func_ov010_021bd14c(Ov010_021bf204 *self);
extern int func_ov010_021bd154(Ov010_021bf204 *self, int value);
extern int func_ov003_021b5964(void *self, int value);
extern int func_ov003_021b5a50(Ov003_021bb224 *self, int value);
extern int func_ov003_021b5bbc(Ov003_021bb224 *self);
extern int func_ov003_021b5d78(Ov003_021bb224 *self);

int func_ov010_021bd2f8(Ov010_021bf204 *self) {
    void *window = &data_ov003_021b9184;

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
                func_0201ee14(self->script);
                self->script = 0;
                func_ov010_021bcfe8(self, 0);
            } else {
                if (self->unkC == 10) {
                    func_ov010_021bcfe8(self, 1);
                }
                self->unk14 += 2;
                if (self->unk14 > 0x1f) {
                    self->unk14 = 0x1f;
                }
                func_ov010_021bd118(self, self->unk14);
            }
        } else if (Script_GetSharedValue(0) & 4) {
            self->script = func_0201ef88(data_0208e1d0);
            Script_Start(self->script);
            self->unk80 = 0;
            func_ov010_021bd118(self, 0);
            func_ov010_021bd154(self, func_ov010_021bd14c(self));
            func_ov010_021bcfe8(self, 0);
            self->unk14 = 0;
            self->unkC = 0;
        }
        if (self->unk10 != 0) {
            if ((Script_GetSharedValue(0) & 8) == 0) {
                func_ov003_021b5970(window, 0);
                func_ov003_021b59dc(window, 0);
                func_ov003_021b5d78(window);
                self->unk10 = 0;
            } else {
                if (self->unkC == 10) {
                    func_ov003_021b5970(window, 1);
                    func_ov003_021b59dc(window, 1);
                }
                if (self->unk14 < 0x1f) {
                    self->unk14 += 2;
                    if (self->unk14 > 0x1f) {
                        self->unk14 = 0x1f;
                    }
                    func_ov003_021b5a50(window, self->unk14);
                }
                func_ov003_021b5964(window, self->unk7c);
                func_ov003_021b5a6c(window, self->unk18);
                func_ov003_021b5bbc(window);
            }
        } else if (func_0201ebf8() > 0 && (Script_GetSharedValue(0) & 8)) {
            func_ov003_021b5dbc(window, 4);
            func_ov003_021b5a50(window, 0);
            func_ov003_021b5970(window, 0);
            func_ov003_021b59dc(window, 0);
            func_ov003_021b5964(window, self->unk7c);
            func_ov003_021b5a6c(window, self->unk18);
            func_ov003_021b5bbc(window);
            self->unk10 = 1;
            self->unk14 = 0;
            self->unkC = 0;
        }
        self->unkC++;
        break;
    case 2:
        return 0;
    }
    self->unk8++;
    return 1;
}
