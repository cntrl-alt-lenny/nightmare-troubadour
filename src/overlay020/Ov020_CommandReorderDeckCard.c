#include "game/ov020_card_word.h"
#include "game/ov020_command.h"

extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandReorderDeckCard(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int expectedArea = gOv020_CommandQueue.current.a;
    int copy = gOv020_CommandQueue.current.b;
    int bottom = gOv020_CommandQueue.current.c;
    u32 location = Ov020_FindCard(copy);
    int area = ((u16)location >> 8) & 0xff;

    if ((u8)area == expectedArea) {
        Ov020CardWord *source = Ov020_GetCardWord(location & 0xff, (u8)area, (u16)(location >> 16));
        Ov020CardWord card = *source;

        Ov020_RemoveDeckCardByWord(player, &card);
        if (bottom != 0) {
            Ov020_PutOnBottomOfDeck(player, &card);
        } else {
            Ov020_PutOnTopOfDeck(player, &card);
        }
        Ov020_StartScreenCommand(0x14, player, 13, 0);
    }
    gOv020_CommandQueue.active = 0;
}
