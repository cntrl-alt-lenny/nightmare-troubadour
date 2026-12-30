#include "../game/ov020_card_word.h"
#include "../game/ov020_shared.h"

extern int Ov020_FindFreeMonsterZoneUncapped(int player);
extern int Ov020_CountActiveCards(int id);
extern u32 Ov020_FindCard(u32 copy);
extern void func_ov020_0223f0ec(void);

void func_ov020_0223ed30(int player, Ov020CardWord *record, int faceUp, int position, u32 sourceAndFlags) {
    int slot = Ov020_FindFreeMonsterZoneUncapped(player);

    if (slot < 0) {
        return;
    }
    if (Ov020_CountActiveCards(0x135d) != 0) {
        faceUp = 1;
    }
    data_ov020_0227d1c0.player = player;
    data_ov020_0227d1c0.slot = slot;
    data_ov020_0227d1c0.faceUp = faceUp;
    data_ov020_0227d1c0.position = position;
    data_ov020_0227d1c0.count = 0;
    data_ov020_0227d1c0.card = record->id;
    data_ov020_0227d1c0.copy = record->index * 2 + record->player;
    data_ov020_0227d1c0.unk12_6 = 3;
    data_ov020_0227d1c0.unk4 = (u16)sourceAndFlags | 4;
    data_ov020_0227d1c0.unk6 = sourceAndFlags >> 16;
    if ((u8)((u16)Ov020_FindCard(data_ov020_0227d1c0.copy) >> 8) == 0xe) {
        data_ov020_0227d1c0.unk4 |= 0x20;
    }
    func_ov020_0223f0ec();
}
