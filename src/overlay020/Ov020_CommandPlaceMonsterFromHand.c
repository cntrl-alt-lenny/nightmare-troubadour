#include "game/ov020_command.h"
#include "game/ov020_duel.h"

extern int Ov020_FindInHand(int player, int copy);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021be508(int player, int slot, Ov020CardWord *card, int value, int active);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021bc3bc(int player, int slot, int effectId);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandPlaceMonsterFromHand(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int cardId = gOv020_CommandQueue.current.a;
    int copy = gOv020_CommandQueue.current.b & 0xff;
    int slot = (gOv020_CommandQueue.current.b >> 8) & 0xff;
    int faceUp = gOv020_CommandQueue.current.c & 0xff;
    int battlePosition = (gOv020_CommandQueue.current.c >> 8) & 0xff;
    int handIndex = Ov020_FindInHand(player, copy);
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        gOv020_CommandQueue.step++;
        return;
    case 1:
        Ov020_CopyCardWord(&gOv020_MovingCard, &gOv020_Duel.players[player & 1].hand[handIndex]);
        from.player = (u16)player;
        from.area = 0xb;
        from.index = (u16)handIndex;
        from.battlePosition = 0;
        from.faceUp = (u16)faceUp;
        to.player = (u16)player;
        to.area = (u16)slot;
        to.index = 0;
        to.battlePosition = (u16)battlePosition;
        to.faceUp = (u16)faceUp;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021be508(player, slot, &gOv020_MovingCard, battlePosition, faceUp);
        if (faceUp) {
            func_ov020_021ca198(player, slot, 1, 1);
        }
        Ov020_StartScreenCommand(0x18, cardId, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_SlotHasEffect(player, 0xb, 0x15c7)) {
            func_ov020_021bd774(player, slot, 1, 0x15c7, func_ov020_021bc3bc(player, 0xb, 0x15c7));
        }
        if (!faceUp) {
            Ov020_StartScreenCommand(0x1d, player, slot, battlePosition);
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (Ov020_IsScreenCommandBusy(0x1d) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
