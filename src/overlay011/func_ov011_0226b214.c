#include "game/main_shared.h"
#include "game/scene2d.h"
#include "game/ov011_shared.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u8 pad4[0x10];
} Ov000Item;

extern unsigned int Touch_IsHeld(void);
extern u32 func_02006590(void);
extern int Ov000_IsFadeOver(void);
extern void func_ov011_0226b1c8(void);

void func_ov011_0226b214(void) {
    Ov011_0227da00 *ptr = &data_ov011_0227da00;

    if (Touch_IsHeld()) {
        return;
    }
    if (func_02006590()) {
        return;
    }
    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (ptr->unkbfe != 0) {
        return;
    }
    if (data_02094c60.unk46 & 0x80) {
        ptr->unkbfc_0++;
        if (ptr->unkbfc_0 == 5) {
            ptr->unkbfc_0 = 0;
        }
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk46 & 0x40) {
        if (ptr->unkbfc_0-- == 0) {
            ptr->unkbfc_0 = 4;
        }
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk46 & 1) {
        ptr->unk648[ptr->unkbfc_0].chosen = 1;
    } else if (data_02094c60.unk46 & 2) {
        func_ov011_0226b1c8();
        Sound_PlayEffect(0x46, -1, 0, 1);
    }
}
