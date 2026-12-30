#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"

extern int Ov020_FindFreeSpellZone(int player);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void Ov020_PayChainEnergyCost(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0221ea74(int event, u32 details);

int func_ov020_021d8c7c(int player, int idx, int flag) {
    /* The game writes bits 0 to 15 only. The high half retains its stack contents. */
    Ov020SummonWord out;
    int r = Ov020_FindFreeSpellZone(player);
    int id;

    id = gOv020_Duel.players[player & 1].hand[idx].id;
    if (Card_GetType(id) == 0x16 && Card_GetIcon(id) == 2) {
        if (Ov020_GetSlot(player, 10)->card.id != 0) {
            Ov020_DestroySlotBySourceId(player, 10, 0, 0);
        }
        r = 10;
    }
    Ov020_PayChainEnergyCost(player);
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x4e), (u16)id,
        (u16)((u8)(gOv020_Duel.players[player & 1].hand[idx].player +
            gOv020_Duel.players[player & 1].hand[idx].index * 2) | ((u8)r << 8)),
        (u16)(flag & 0xff));
    if (flag == 0) {
        out.bits.copy = gOv020_Duel.players[player & 1].hand[idx].player +
            gOv020_Duel.players[player & 1].hand[idx].index * 2;
        out.bits.player = player;
        out.bits.slot = idx;
        out.bits.position = 0;
        out.bits.faceUp = 0;
        out.bits.bit15 = 0;
        func_ov020_0221ea74(10, out.raw);
    }
    return r;
}
