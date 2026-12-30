#include "../game/main_shared.h"
#include "../game/ov006_shared.h"

extern u32 data_020962ec[];

extern u32 func_02006488(void);
extern int func_ov006_021ba954(Ov006_021bb7dc *self);
extern int func_ov006_021b9e3c(Ov006_021bb7dc *self);

static inline int IsBusy(Ov006_021c03f4 *state) {
    if (state->text.rest != 0 && *state->text.rest != 0) {
        return 1;
    }
    return 0;
}

int func_ov006_021bb418(Ov006_021bb7dc *self) {
    u16 keys = data_02093340.unk44;
    Ov006_021c03f4 *state = &data_ov006_021be274;

    if ((!IsBusy(state) && ((keys & 1) || func_02006488())) || (keys & 2)) {
        int id;

        self->unk8 = 0;
        self->unk40 = 1;
        id = self->unk6C[self->unk30 + 1 + self->unk28].node->id;
        data_020962ec[id / 32] |= 1u << (id % 32);
        func_ov006_021ba954(self);
        func_ov006_021b9e3c(self);
    } else if ((keys & 0x301) || func_02006488()) {
        data_ov006_021be274.unk14 = 1;
    }
    return 1;
}
