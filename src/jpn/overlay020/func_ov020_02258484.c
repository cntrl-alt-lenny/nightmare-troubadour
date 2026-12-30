#include "nnsys/g2d.h"
#include "game/oam_manager.h"
#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_position.h"
#include "../game/sprite_cell.h"

extern OamManager gOv020_BoardOamManager;
extern void func_ov020_0225686c(Ov020BoardCard *card);

/* The base position uses an output pointer. Returning a point adds a copy in the area 10 call. */
void func_ov020_02258484(Ov020PileView *pile) {
    Ov020Point position;
    Sprite icon;
    Ov020Point result;
    int height, x, y;

    if (pile->count == 0) {
        return;
    }
    func_ov020_0225686c(&pile->top);
    if (Ov020_GetCardAnimationBusyValue(&pile->top) != 0 ||
            Ov020_GetCardAnimationBusyValue(&pile->second) != 0) {
        func_ov020_0225686c(&pile->second);
    }
    height = pile->count / 10;
    if (height > 3) {
        height = 3;
    }
    if (height == 0) {
        return;
    }
    Ov020_GetPileBasePosition(&result, pile->location.player, pile->location.area);
    position = result;
    x = pile->location.area == 12;
    x ^= pile->location.player == (gOv020_DuelInfo.localPlayer ^ 1);
    height = height - 1 + x * 3;
    y = position.y - 16;
    x = position.x - 16;
    icon.attr01 = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x80000000);
    icon.attr2 = ((height << 9) + 0x800) / 128 | 0x2800;
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &icon, 1);
}
