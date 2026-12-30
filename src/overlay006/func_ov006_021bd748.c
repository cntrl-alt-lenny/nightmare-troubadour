#include "game/main_shared.h"
#include "game/ov006_shared.h"

extern u32 data_02097c0c[];

extern u32 func_02006590(void);
extern int func_ov006_021bcc84(Ov006_021bb7dc *self);
extern int func_ov006_021bc138(Ov006_021bb7dc *self);

static inline int IsBusy(Ov006_021c03f4 *state) {
    if (state->unk40.id != 0 && *state->unk40.data != 0) {
        return 1;
    }
    return 0;
}

int func_ov006_021bd748(Ov006_021bb7dc *self) {
    u16 keys = data_02094c60.unk44;
    Ov006_021c03f4 *state = &data_ov006_021c03f4;

    if ((!IsBusy(state) && ((keys & 1) || func_02006590())) || (keys & 2)) {
        int id;

        self->unk8 = 0;
        self->unk40 = 1;
        id = self->unk6C[self->unk30 + 1 + self->unk28].node->id;
        data_02097c0c[id / 32] |= 1u << (id % 32);
        func_ov006_021bcc84(self);
        func_ov006_021bc138(self);
    } else if ((keys & 0x301) || func_02006590()) {
        data_ov006_021c03f4.unk14 = 1;
    }
    return 1;
}
