#include "game/ov000_object.h"
#include "game/ov000_core.h"
#include "game/ov000_shared.h"
#include "game/ov011_shared.h"

typedef struct {
    int unk0[5];
} Offsets;

extern Ov011_0227da00 data_ov011_0227da00;
extern const Offsets data_ov011_0226c248;
extern int func_ov011_0226b39c(void);
extern void func_ov011_0226b214(void);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);
extern int func_ov000_021bb228(Ov000Object *obj);
extern int func_ov011_0226afc0(void);
extern void func_ov011_0226b1c8(void);
extern int func_ov011_0226b08c(u32 index);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov000_021b64ac(Ov000Button *button);
extern int func_ov000_021bb0e0(Ov000_021bb0d0 *owner);

int func_ov011_0226add4(void) {
    Ov011_0227da00 *ptr = &data_ov011_0227da00;
    u32 i;
    u32 index;

    func_ov011_0226b39c();
    if (!ptr->unkc00_16) {
        return 0;
    }
    func_ov011_0226b214();
    index = ptr->unkbfc_0;
    if (index != ptr->unkbfc_4) {
        Offsets offsets = data_ov011_0226c248;

        ptr->unkbfc_4 = index;
        func_ov000_021bb654(&ptr->unke0, 0,
                            ((ptr->unkbfc_0 * 0x1a + 0x18) << 12) + offsets.unk0[ptr->unkbfc_0]);
    }
    func_ov000_021bb228(&ptr->unk0);
    func_ov000_021bb228(&ptr->unkb20);
    func_ov000_021bb228(&ptr->unke0);
    switch (ptr->unkBFC_16) {
    case 0:
        if (func_ov011_0226afc0()) {
            ptr->unkBFC_16++;
        }
        break;
    case 1:
        ptr->unkBFC_24++;
        if (ptr->unkBFC_24 >= 0x20) {
            func_ov011_0226b1c8();
            func_ov011_0226b08c(ptr->unkbfc_0);
            ptr->unkBFC_16++;
        }
        func_ov000_021bb6b4(&ptr->unke0, (ptr->unkBFC_24 & 8) != 0);
        break;
    case 2:
        break;
    }
    for (i = 0; i < 5; i++) {
        if (Ov000_IsFadeOver() && ptr->unkBFC_16 == 0) {
            func_ov000_021b64ac(&ptr->unk648[i]);
        }
        Ov000_DrawButton(&ptr->unk648[i]);
    }
    for (i = 0; i < 5; i++) {
        func_ov000_021bb0e0(&ptr->unk1d4[i]);
    }
    for (i = 0; i < 5; i++) {
        func_ov000_021bb228(&ptr->unk6ac[i].unk0);
    }
    return 1;
}
