#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

extern Ov020Summon data_ov020_0227f840;
extern int Ov020_FindFreeMonsterZoneUncapped(int player);
extern int Ov020_CountActiveCards(int id);
extern u32 Ov020_FindCard(u32 copy);
extern void func_ov020_022414d4(void);

void func_ov020_02241118(int player, Ov020CardWord *record, int faceUp, int position, u32 sourceAndFlags) {
    Ov020CardWordView *card = (Ov020CardWordView *)record;
    int slot = Ov020_FindFreeMonsterZoneUncapped(player);

    if (slot < 0) {
        return;
    }
    if (Ov020_CountActiveCards(0x135d) != 0) {
        faceUp = 1;
    }
    data_ov020_0227f840.player = player;
    data_ov020_0227f840.slot = slot;
    data_ov020_0227f840.faceUp = faceUp;
    data_ov020_0227f840.position = position;
    data_ov020_0227f840.count = 0;
    data_ov020_0227f840.card = card->id;
    data_ov020_0227f840.copy = card->copyHigh * 2 + card->copyLow;
    data_ov020_0227f840.unk12_6 = 3;
    data_ov020_0227f840.unk4 = (u16)sourceAndFlags | 4;
    data_ov020_0227f840.unk6 = sourceAndFlags >> 16;
    if ((u8)((u16)Ov020_FindCard(data_ov020_0227f840.copy) >> 8) == 0xe) {
        data_ov020_0227f840.unk4 |= 0x20;
    }
    func_ov020_022414d4();
}
