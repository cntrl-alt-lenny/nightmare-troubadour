#include "game/ov020_command.h"
#include "game/ov020_duel.h"

extern int Ov020_FindInHand(int player, int copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021be388(int player, int slot, Ov020CardWord *card, int active);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);

void Ov020_CommandPlaceSpellOrTrap(void) {
    int handIndex;
    int player;
    int cardId;
    int slot;
    int faceUp;
    int unk7;
    int copy;
    Ov020CardLocation from, to;

    player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    cardId = gOv020_CommandQueue.current.a;
    copy = (u8)gOv020_CommandQueue.current.b;
    slot = (u8)(gOv020_CommandQueue.current.b >> 8);
    faceUp = (u8)gOv020_CommandQueue.current.c;
    unk7 = (u8)(gOv020_CommandQueue.current.c >> 8);
    handIndex = Ov020_FindInHand(player, copy);
    switch (gOv020_CommandQueue.step) {
    case 0:
        if (unk7 == 0) {
            Ov020_StartScreenCommand(0x41, player, cardId, faceUp);
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x41)) {
            return;
        }
        Ov020_CopyCardWord(&gOv020_MovingCard, &gOv020_Duel.players[player & 1].hand[handIndex]);
        from.player = player;
        from.area = 0xb;
        from.index = handIndex;
        from.battlePosition = 0;
        from.faceUp = faceUp;
        to.player = player;
        to.area = slot;
        to.index = 0;
        to.battlePosition = 0;
        to.faceUp = faceUp;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021be388(player, slot, &gOv020_MovingCard, faceUp);
        if (unk7 == 0 && faceUp) {
            func_ov020_021ca198(player, slot, 1, 1);
        }
        Ov020_StartScreenCommand(0x18, cardId, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (faceUp == 0) {
            Ov020_StartScreenCommand(0x1d, player, slot, 0);
        } else if (unk7 == 0) {
            Ov020_StartScreenCommand(0x40, player, cardId, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (Ov020_IsScreenCommandBusy(0x1d)) {
            return;
        }
        if (Ov020_IsScreenCommandBusy(0x40)) {
            return;
        }
        gOv020_CommandQueue.active = 0;
        return;
    }
}
