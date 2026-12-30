#include "game/ov020_battle.h"
#include "game/ov020_command.h"
#include "game/ov020_duel.h"
#include "game/ov020_saved_slots.h"

typedef struct {
    int unk0;
    u8 pad4[0x24];
} Unk_0227f96c;

extern Unk_0227f96c data_ov020_0227f96c[];
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void Ov020_RemoveLinksFromSlot(int player, int slot);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

void Ov020_CommandSaveBattleSlot(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;
    int index = gOv020_CommandQueue.current.b;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        from.player = (u16)player;
        from.area = 0;
        from.index = (u16)slot;
        from.battlePosition = Ov020_GetSlot(player, slot)->battlePosition;
        from.faceUp = Ov020_GetSlot(player, slot)->faceUp;
        to.player = (u16)player;
        to.area = (u16)slot;
        to.index = 0xff;
        to.battlePosition = from.battlePosition;
        to.faceUp = from.faceUp;
        Ov020_StartScreenCommand(0x19, Ov020_GetSlot(player, slot)->card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        Ov020_RemoveLinksFromSlot(player, slot);
        Ov020_CopyDuelBytes(&gOv020_SavedBattleSlots[index], Ov020_GetSlot(player, slot), sizeof(Ov020Slot));
        gOv020_SavedBattleSlots[index].card.used = data_ov020_0227f96c[gOv020_Battle.player ^ index].unk0;
        Ov020_ClearDuelBytes(Ov020_GetSlot(player, slot), sizeof(Ov020Slot));
        gOv020_Duel.leavingSlots &= ~(1 << (slot + (player << 4)));
        gOv020_CommandQueue.active = 0;
        return;
    }
}
