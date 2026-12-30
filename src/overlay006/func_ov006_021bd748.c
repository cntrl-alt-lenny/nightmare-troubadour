#include "game/main_shared.h"
#include "game/ov006_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *script;
    char pad4[0x10];
    int unk14;
    char pad18[0x28];
    union {
        int id;
        char *data;
    } unk40;
    char pad44[0x10];
    int unk54;
} UnkStruct2;

extern UnkStruct2 data_ov006_021c03f4;
extern Main_02094c60 data_02094c60;
extern u32 data_02097c0c[];

extern int func_02006590(void);
extern int func_ov006_021bcc84(Ov006_021bb7dc *self);
extern int func_ov006_021bc138(Ov006_021bb7dc *self);

static inline int IsBusy(UnkStruct2 *state) {
    if (state->unk40.id != 0 && *state->unk40.data != 0) {
        return 1;
    }
    return 0;
}

int func_ov006_021bd748(Ov006_021bb7dc *self) {
    u16 keys = data_02094c60.unk44;
    UnkStruct2 *state = &data_ov006_021c03f4;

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
