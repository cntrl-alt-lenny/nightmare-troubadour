#include "game/ov020_command.h"
#include "game/ov020_player_fields.h"

typedef union {
    u16 raw;
    struct {
        u16 player : 1;
        u16 area : 5;
        u16 index : 8;
        u16 faceUp : 1;
        u16 battlePosition : 1;
    } location;
} Ov020Selection;

extern int Card_IsFusion(int id);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandReturnGraveToDeck(void) {
    Ov020Selection source;
    Ov020Selection dest;
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    if (gOv020_CommandQueue.step != 0) {
        return;
    }
    if (gOv020_Duel_GraveCount[player & 1].value != 0) {
        Ov020_CopyCardWord(&gOv020_MovingCard,
                Ov020_GetCardWord(player, 14, gOv020_Duel_GraveCount[player & 1].value - 1));
        source.location.player = (u16)player;
        source.location.area = 14;
        source.location.index = (u16)(gOv020_Duel_GraveCount[player & 1].value - 1);
        source.location.battlePosition = 0;
        source.location.faceUp = 1;
        dest.location.player = (u16)player;
        dest.location.area = (u16)(Card_IsFusion(gOv020_CommandQueue.card.id) ? 12 : 13);
        dest.location.index = 0;
        dest.location.battlePosition = 0;
        dest.location.faceUp = 0;
        func_ov020_021c4e9c(player, 14, gOv020_Duel_GraveCount[player & 1].value - 1);
        func_ov020_021c4d74(dest.location.player, dest.location.area, dest.location.index,
                &gOv020_MovingCard);
        Ov020_StartScreenCommand(24, gOv020_CommandQueue.card.id, source.raw, dest.raw);
    } else {
        gOv020_CommandQueue.active = 0;
    }
}
