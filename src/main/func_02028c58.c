#include "game/card_text.h"
#include "game/memory_clear.h"

extern BOOL Wireless_HasActivity(void);
extern void func_02028780(int visible);
extern void func_02028a78(void);
extern void func_02028898(int nextPage);
extern void func_020281dc(void);

void func_02028c58(int id) {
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
        func_02028780(0);
        return;
    }
    if (gCardText.unk04 == id) {
        return;
    }
    gCardText.unk04 = id;
    func_02028a78();
    func_02028898(0);
    func_020281dc();
}
