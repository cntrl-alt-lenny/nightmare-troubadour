#include "game/ov020_command.h"
#include "game/ov020_player.h"

extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_021bd034(int oldSource, u16 newSource);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandSwapSlots(void) {
    int firstPlayer = gOv020_CommandQueue.current.a & 0xff;
    int firstSlot = (gOv020_CommandQueue.current.a >> 8) & 0xff;
    int secondPlayer = gOv020_CommandQueue.current.b & 0xff;
    int secondSlot = (gOv020_CommandQueue.current.b >> 8) & 0xff;
    Ov020Slot secondCopy;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (!Ov020_GetSlot(firstPlayer, firstSlot)->card.id) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        if (!Ov020_GetSlot(secondPlayer, secondSlot)->card.id) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        Ov020_CopyDuelBytes(&secondCopy, Ov020_GetSlot(secondPlayer, secondSlot), sizeof(Ov020Slot));
        Ov020_CopyDuelBytes(Ov020_GetSlot(secondPlayer, secondSlot),
                Ov020_GetSlot(firstPlayer, firstSlot), sizeof(Ov020Slot));
        Ov020_CopyDuelBytes(Ov020_GetSlot(firstPlayer, firstSlot), &secondCopy, sizeof(Ov020Slot));
        Ov020_GetSlot(firstPlayer, firstSlot)->flags &= ~0x100000;
        Ov020_GetSlot(secondPlayer, secondSlot)->flags &= ~0x100000;
        func_ov020_021bd034((u16)((u8)firstPlayer | ((u8)firstSlot << 8)),
                (u16)((u8)(secondPlayer + 2) | ((u8)secondSlot << 8)));
        func_ov020_021bd034((u16)((u8)secondPlayer | ((u8)secondSlot << 8)),
                (u16)((u8)firstPlayer | ((u8)firstSlot << 8)));
        func_ov020_021bd034((u16)((u8)(secondPlayer + 2) | ((u8)secondSlot << 8)),
                (u16)((u8)secondPlayer | ((u8)secondSlot << 8)));
        gOv020_CommandQueue.current.c = Ov020_GetSlot(firstPlayer, firstSlot)->card.id;
        gOv020_CommandQueue.card.id = Ov020_GetSlot(secondPlayer, secondSlot)->card.id;
        Ov020_GetSlot(firstPlayer, firstSlot)->card.id = 0;
        Ov020_GetSlot(secondPlayer, secondSlot)->card.id = 0;
        gOv020_CommandQueue.step++;
        return;
    case 1:
        from.player = (u16)firstPlayer;
        from.area = (u16)firstSlot;
        from.index = 0;
        from.battlePosition = (u16)Ov020_GetSlot(firstPlayer, firstSlot)->battlePosition;
        from.faceUp = (u16)Ov020_GetSlot(firstPlayer, firstSlot)->faceUp;
        to.player = (u16)secondPlayer;
        to.area = (u16)secondSlot;
        to.index = 0;
        to.battlePosition = (u16)Ov020_GetSlot(secondPlayer, secondSlot)->battlePosition;
        to.faceUp = (u16)Ov020_GetSlot(secondPlayer, secondSlot)->faceUp;
        Ov020_StartScreenCommand(0x1a, 0, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        Ov020_GetSlot(firstPlayer, firstSlot)->card.id = gOv020_CommandQueue.current.c;
        Ov020_GetSlot(secondPlayer, secondSlot)->card.id = gOv020_CommandQueue.card.id;
        break;
    }
    gOv020_CommandQueue.active = 0;
}
