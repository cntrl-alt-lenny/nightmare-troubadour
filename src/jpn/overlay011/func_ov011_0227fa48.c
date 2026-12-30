#include "../game/ov000_object.h"
#include "../game/ov000_core.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

typedef struct {
    int unk0[5];
} Offsets;

extern const Offsets data_ov011_02280eb4;
extern int func_ov011_02280010(void);
extern void func_ov011_0227fe88(void);
extern void func_ov000_021b94a8(Ov000Object *self, int x, int y);
extern int func_ov000_021b907c(Ov000Object *obj);
extern int func_ov011_0227fc34(void);
extern void func_ov011_0227fe3c(void);
extern int func_ov011_0227fd00(u32 index);

int func_ov011_0227fa48(void) {
    Ov011_0227da00 *ptr = &data_ov011_02292660;
    u32 i;
    u32 index;

    func_ov011_02280010();
    if (!ptr->unkc00_16) {
        return 0;
    }
    func_ov011_0227fe88();
    index = ptr->unkbfc_0;
    if (index != ptr->unkbfc_4) {
        Offsets offsets = data_ov011_02280eb4;

        ptr->unkbfc_4 = index;
        func_ov000_021b94a8(&ptr->unke0, 0,
                            ((ptr->unkbfc_0 * 0x1a + 0x18) << 12) + offsets.unk0[ptr->unkbfc_0]);
    }
    func_ov000_021b907c(&ptr->unk0);
    func_ov000_021b907c(&ptr->unkb20);
    func_ov000_021b907c(&ptr->unke0);
    switch (ptr->unkBFC_16) {
    case 0:
        if (func_ov011_0227fc34()) {
            ptr->unkBFC_16++;
        }
        break;
    case 1:
        ptr->unkBFC_24++;
        if (ptr->unkBFC_24 >= 0x20) {
            func_ov011_0227fe3c();
            func_ov011_0227fd00(ptr->unkbfc_0);
            ptr->unkBFC_16++;
        }
        func_ov000_021b9508(&ptr->unke0, (ptr->unkBFC_24 & 8) != 0);
        break;
    case 2:
        break;
    }
    for (i = 0; i < 5; i++) {
        if (Ov000_IsFadeOver() && ptr->unkBFC_16 == 0) {
            func_ov000_021b430c(&ptr->unk648[i]);
        }
        Ov000_DrawButton(&ptr->unk648[i]);
    }
    for (i = 0; i < 5; i++) {
        func_ov000_021b8f34(&ptr->unk1d4[i]);
    }
    for (i = 0; i < 5; i++) {
        func_ov000_021b907c(&ptr->unk6ac[i].unk0);
    }
    return 1;
}
