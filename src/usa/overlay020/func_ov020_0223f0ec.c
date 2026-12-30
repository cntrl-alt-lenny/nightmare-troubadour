#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern int Card_IsToon(int id);
extern void func_ov020_0223f374(void);

void func_ov020_0223f0ec(int player, int slot) {
    data_ov020_0227d460.player = player;
    data_ov020_0227d460.slot = slot;
    data_ov020_0227d460.faceUp = 1;
    data_ov020_0227d460.position = 0;
    data_ov020_0227d460.count = 0;
    data_ov020_0227d460.copy = Ov020_GetSlot(player, slot)->card.index * 2
        + Ov020_GetSlot(player, slot)->card.player;
    data_ov020_0227d460.card = Ov020_GetSlot(player, slot)->card.id;
    data_ov020_0227d460.unk12_6 = 2;
    data_ov020_0227d460.unk4 = 2;
    if (Card_IsToon(Ov020_GetSlot(player, slot)->card.id)) {
        data_ov020_0227d460.unk4 = 4;
    }
    data_ov020_0227d460.unk6 = 0;
    func_ov020_0223f374();
}
