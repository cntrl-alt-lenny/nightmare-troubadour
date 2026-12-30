#include "../game/card_text.h"

extern void func_02028b78(int arg0);
extern BOOL Wireless_HasActivity(void);

void func_02028e74(int arg0, int arg1) {
    gCardText.unk5c = arg0;
    gCardText.unk60 = arg1;
    func_02028b78(0);
    gCardText.unk04 = -1;
    gCardText.phase = 0;
    gCardText.unk0c = Wireless_HasActivity() ? 0xf0 : 0x100;
}
