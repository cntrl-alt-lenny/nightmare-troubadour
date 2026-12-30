#include "game/ov020_command.h"
#include "game/ov020_player.h"

extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern void func_ov020_021be508(int player, int slot, Ov020CardWord *card, int value, int active);
extern void func_ov020_021be388(int player, int slot, Ov020CardWord *card, int active);
extern int func_ov020_021be5ec(int player);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021cb1e0(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.current.a & 0xff;
    int offset = (gOv020_CommandQueue.current.a >> 8) & 0xff;
    int cardId = gOv020_CommandQueue.current.b;
    int flags = gOv020_CommandQueue.current.c;
    Ov020CardLocation packed;

    packed.player = (u16)player;
    packed.area = (u16)area;
    packed.index = (u16)offset;
    packed.faceUp = (u16)(flags % 10);
    packed.battlePosition = (u16)(flags / 10);
    if (Ov020_GetRawCardIdAt(player, area, offset) != 0) {
        ((Ov020CardWord *)Ov020_GetCardWord(player, area, offset))->id = cardId;
    } else {
        Ov020CardWord slot = {0};

        slot.id = cardId;
        slot.player = player;
        slot.marked = 1;
        if (area < 5) {
            func_ov020_021be508(player, area, &slot, packed.battlePosition, packed.faceUp);
            Ov020_GetSlot(player, area)->flags &= ~0x100000;
        } else if (area <= 10) {
            func_ov020_021be388(player, area, &slot, packed.faceUp);
            Ov020_GetSlot(player, area)->flags &= ~0x80000;
        }
        ((Ov020CardWord *)Ov020_GetCardWord(player, area, 0))->index = func_ov020_021be5ec(player);
    }
    Ov020_StartScreenCommand(0x1c, *(u16 *)&packed, cardId, 0);
    gOv020_CommandQueue.active = 0;
}
