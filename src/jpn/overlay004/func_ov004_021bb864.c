#include "../game/ov004_shared.h"
#include "../game/ov003_shared.h"

extern int func_ov003_021b58dc(Ov003_021bb224 *self, int value);
extern int func_ov003_021b5a34(Ov003_021bb224 *self);
extern int func_0201ebb0(void);

int func_ov004_021bb864(Ov004_021bedd4 *self) {
    void *window = &data_ov003_021b8fa4;

    if (self->unk4 != 0) {
        if (self->unk0 == 0x3c) {
            func_ov003_021b57fc(window, 1);
            func_ov003_021b5868(window, 1);
        }
        self->unk8 += 2;
        if (self->unk8 > 0x1f) {
            self->unk8 = 0x1f;
        }
        func_ov003_021b58dc(window, self->unk8);
        func_ov003_021b58f8(window, self->unkC);
        func_ov003_021b5a34(window);
    } else {
        if (func_0201ebb0() > 0 && (Script_GetSharedValue(0) & 0x80)) {
            func_ov003_021b5c10(window, 2);
            func_ov003_021b58dc(window, 0);
            func_ov003_021b57fc(window, 0);
            func_ov003_021b5868(window, 0);
            func_ov003_021b58f8(window, self->unkC);
            func_ov003_021b5a34(window);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        self->unk0 = 0;
    }
    self->unk0++;
    return 1;
}
