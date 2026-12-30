#include "../game/main_shared.h"
#include "../game/ov006_shared.h"

extern u32 data_0209634c[];

extern u32 func_020064b8(void);
extern int func_ov006_021bab68(Ov006_021bb7dc *self);
extern int func_ov006_021ba01c(Ov006_021bb7dc *self);

static inline int IsBusy(Ov006_021c03f4 *state) {
    if (state->text.rest != 0 && *state->text.rest != 0) {
        return 1;
    }
    return 0;
}

int func_ov006_021bb62c(Ov006_021bb7dc *self) {
    u16 keys = data_020933a0.unk44;
    Ov006_021c03f4 *state = &data_ov006_021be474;

    if ((!IsBusy(state) && ((keys & 1) || func_020064b8())) || (keys & 2)) {
        int id;

        self->unk8 = 0;
        self->unk40 = 1;
        id = self->unk6C[self->unk30 + 1 + self->unk28].node->id;
        data_0209634c[id / 32] |= 1u << (id % 32);
        func_ov006_021bab68(self);
        func_ov006_021ba01c(self);
    } else if ((keys & 0x301) || func_020064b8()) {
        data_ov006_021be474.unk14 = 1;
    }
    return 1;
}
