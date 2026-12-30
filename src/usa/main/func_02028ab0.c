#include <nitro/mi.h>
#include "../game/card_text.h"

extern BOOL Wireless_HasActivity(void);
extern void func_020285d8(int visible);
extern void func_020288d0(void);
extern void func_020286f0(int nextPage);
extern void func_02028034(void);

void func_02028ab0(int id) {
    if (!gCardText.visible) {
        return;
    }
    gCardText.icon = id > 0 ? 1 : 0;
    if (!gCardText.icon) {
        gCardText.unk04 = id;
        if (Wireless_HasActivity()) {
            MI_CpuClearFast(Layer_GetMap(gCardText.unk5c), 0x3c);
            MI_CpuClearFast(Layer_GetMap(gCardText.unk5c) + 0x20, 0x3c);
        } else {
            MI_CpuClearFast(Layer_GetMap(gCardText.unk5c), 0x80);
        }
        func_020285d8(0);
        return;
    }
    if (gCardText.unk04 == id) {
        return;
    }
    gCardText.unk04 = id;
    func_020288d0();
    func_020286f0(0);
    func_02028034();
}
