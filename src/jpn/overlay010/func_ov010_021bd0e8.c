#include "../game/ov010_shared.h"
#include "../game/script_player.h"
#include "../game/ov003_shared.h"

extern const u32 data_0208e170[];

extern int func_0201ebb0(void);
extern int func_ov010_021bcdd8(Ov010_021bf204 *self, int show);
extern int func_ov010_021bcf08(Ov010_021bf204 *self, int value);
extern int func_ov010_021bcf3c(Ov010_021bf204 *self);
extern int func_ov010_021bcf44(Ov010_021bf204 *self, int value);
extern int func_ov003_021b57f0(void *self, int value);
extern int func_ov003_021b58dc(Ov003_021bb224 *self, int value);
extern int func_ov003_021b5a34(Ov003_021bb224 *self);
extern int func_ov003_021b5bcc(Ov003_021bb224 *self);

int func_ov010_021bd0e8(Ov010_021bf204 *self) {
    void *window = &data_ov003_021b8fa4;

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
                func_ov010_021bcdd8(self, 0);
            } else {
                if (self->unkC == 10) {
                    func_ov010_021bcdd8(self, 1);
                }
                self->unk14 += 2;
                if (self->unk14 > 0x1f) {
                    self->unk14 = 0x1f;
                }
                func_ov010_021bcf08(self, self->unk14);
            }
        } else if (Script_GetSharedValue(0) & 4) {
            self->script = func_0201ef40(data_0208e170);
            Script_Start(self->script);
            self->unk80 = 0;
            func_ov010_021bcf08(self, 0);
            func_ov010_021bcf44(self, func_ov010_021bcf3c(self));
            func_ov010_021bcdd8(self, 0);
            self->unk14 = 0;
            self->unkC = 0;
        }
        if (self->unk10 != 0) {
            if ((Script_GetSharedValue(0) & 8) == 0) {
                func_ov003_021b57fc(window, 0);
                func_ov003_021b5868(window, 0);
                func_ov003_021b5bcc(window);
                self->unk10 = 0;
            } else {
                if (self->unkC == 10) {
                    func_ov003_021b57fc(window, 1);
                    func_ov003_021b5868(window, 1);
                }
                if (self->unk14 < 0x1f) {
                    self->unk14 += 2;
                    if (self->unk14 > 0x1f) {
                        self->unk14 = 0x1f;
                    }
                    func_ov003_021b58dc(window, self->unk14);
                }
                func_ov003_021b57f0(window, self->unk7c);
                func_ov003_021b58f8(window, self->unk18);
                func_ov003_021b5a34(window);
            }
        } else if (func_0201ebb0() > 0 && (Script_GetSharedValue(0) & 8)) {
            func_ov003_021b5c10(window, 4);
            func_ov003_021b58dc(window, 0);
            func_ov003_021b57fc(window, 0);
            func_ov003_021b5868(window, 0);
            func_ov003_021b57f0(window, self->unk7c);
            func_ov003_021b58f8(window, self->unk18);
            func_ov003_021b5a34(window);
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
